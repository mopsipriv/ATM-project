const jwt = require('jsonwebtoken');

function authMiddleware(req, res, next) {
    const authHeader = req.headers.authorization;

    if (!authHeader) {
        return res.status(401).json({ error: 'Token missing' });
    }

    const parts = authHeader.split(' ');
    if (parts.length !== 2 || parts[0] !== 'Bearer') {
        return res.status(401).json({ error: 'Invalid authorization header format' });
    }

    const token = parts[1];
    const secret = process.env.MY_SECRET;

    if (!secret) {
        return res.status(500).json({ error: 'Server auth configuration error' });
    }

    jwt.verify(token, secret, function (err, decodedToken) {
        if (err) {
            return res.status(403).json({ error: 'Invalid or expired token' });
        }

        req.user = decodedToken;
        next();
    });
}
 
module.exports = authMiddleware;