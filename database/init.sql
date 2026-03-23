-- MySQL Workbench Forward Engineering

SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0;
SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0;
SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='ONLY_FULL_GROUP_BY,STRICT_TRANS_TABLES,NO_ZERO_IN_DATE,NO_ZERO_DATE,ERROR_FOR_DIVISION_BY_ZERO,NO_ENGINE_SUBSTITUTION';

-- -----------------------------------------------------
-- Schema mydb
-- -----------------------------------------------------
-- -----------------------------------------------------
-- Schema bank_project
-- -----------------------------------------------------

-- -----------------------------------------------------
-- Schema bank_project
-- -----------------------------------------------------
CREATE SCHEMA IF NOT EXISTS `bank_project` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci ;
USE `bank_project` ;

-- -----------------------------------------------------
-- Table `bank_project`.`users`
-- -----------------------------------------------------
CREATE TABLE IF NOT EXISTS `bank_project`.`users` (
  `id_user` INT NOT NULL AUTO_INCREMENT,
  `fname` VARCHAR(45) NOT NULL,
  `lname` VARCHAR(45) NOT NULL,
  `address` VARCHAR(100) NULL DEFAULT NULL,
  `phone_number` VARCHAR(20) NULL DEFAULT NULL,
  `email` VARCHAR(45) NOT NULL,
  `password_hash` VARCHAR(255) NOT NULL,
  PRIMARY KEY (`id_user`),
  UNIQUE INDEX `email` (`email` ASC) VISIBLE)
ENGINE = InnoDB
DEFAULT CHARACTER SET = utf8mb4
COLLATE = utf8mb4_0900_ai_ci;


-- -----------------------------------------------------
-- Table `bank_project`.`accounts`
-- -----------------------------------------------------
CREATE TABLE IF NOT EXISTS `bank_project`.`accounts` (
  `id_account` INT NOT NULL AUTO_INCREMENT,
  `account_type` ENUM('debit', 'credit') NOT NULL,
  `balance` DECIMAL(10,2) NOT NULL DEFAULT '0.00',
  `credit_limit` DECIMAL(10,2) NOT NULL DEFAULT '0.00',
  `id_user` INT NOT NULL,
  PRIMARY KEY (`id_account`),
  INDEX `fk_account_user` (`id_user` ASC) VISIBLE,
  CONSTRAINT `fk_account_user`
    FOREIGN KEY (`id_user`)
    REFERENCES `bank_project`.`users` (`id_user`)
    ON DELETE CASCADE)
ENGINE = InnoDB
DEFAULT CHARACTER SET = utf8mb4
COLLATE = utf8mb4_0900_ai_ci;


-- -----------------------------------------------------
-- Table `bank_project`.`cards`
-- -----------------------------------------------------
CREATE TABLE IF NOT EXISTS `bank_project`.`cards` (
  `id_card` INT NOT NULL AUTO_INCREMENT,
  `card_number` VARCHAR(20) NOT NULL,
  `pin_hash` VARCHAR(255) NOT NULL,
  `locked` TINYINT NULL DEFAULT '0',
  `attempts` INT NULL DEFAULT '0',
  `id_user` INT NOT NULL,
  PRIMARY KEY (`id_card`),
  UNIQUE INDEX `card_number` (`card_number` ASC) VISIBLE,
  INDEX `fk_card_user` (`id_user` ASC) VISIBLE,
  CONSTRAINT `fk_card_user`
    FOREIGN KEY (`id_user`)
    REFERENCES `bank_project`.`users` (`id_user`)
    ON DELETE CASCADE)
ENGINE = InnoDB
DEFAULT CHARACTER SET = utf8mb4
COLLATE = utf8mb4_0900_ai_ci;


-- -----------------------------------------------------
-- Table `bank_project`.`card_accounts`
-- -----------------------------------------------------
CREATE TABLE IF NOT EXISTS `bank_project`.`card_accounts` (
  `id_card` INT NOT NULL,
  `id_account` INT NOT NULL,
  PRIMARY KEY (`id_card`, `id_account`),
  INDEX `fk_ca_account` (`id_account` ASC) VISIBLE,
  CONSTRAINT `fk_ca_account`
    FOREIGN KEY (`id_account`)
    REFERENCES `bank_project`.`accounts` (`id_account`)
    ON DELETE CASCADE,
  CONSTRAINT `fk_ca_card`
    FOREIGN KEY (`id_card`)
    REFERENCES `bank_project`.`cards` (`id_card`)
    ON DELETE CASCADE)
ENGINE = InnoDB
DEFAULT CHARACTER SET = utf8mb4
COLLATE = utf8mb4_0900_ai_ci;


-- -----------------------------------------------------
-- Table `bank_project`.`transactions`
-- -----------------------------------------------------
CREATE TABLE IF NOT EXISTS `bank_project`.`transactions` (
  `id_transaction` INT NOT NULL AUTO_INCREMENT,
  `id_account` INT NOT NULL,
  `amount` DECIMAL(10,2) NOT NULL,
  `transaction_time` TIMESTAMP NULL DEFAULT CURRENT_TIMESTAMP,
  `operation_type` VARCHAR(45) NOT NULL,
  PRIMARY KEY (`id_transaction`),
  INDEX `fk_tran_account` (`id_account` ASC) VISIBLE,
  CONSTRAINT `fk_tran_account`
    FOREIGN KEY (`id_account`)
    REFERENCES `bank_project`.`accounts` (`id_account`)
    ON DELETE CASCADE)
ENGINE = InnoDB
DEFAULT CHARACTER SET = utf8mb4
COLLATE = utf8mb4_0900_ai_ci;


SET SQL_MODE=@OLD_SQL_MODE;
SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS;
SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS;
