// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-tariff - before it reaches the ledger

import { BrokerTariff } from './broker-tariff.model';

function checkTariffNo(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkQuantity(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkContactEmail(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkContainerCount(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

export function validateBrokerTariff(rec: Partial<BrokerTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkQuantity(rec, errors);
  checkContactEmail(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedTs(rec, errors);
  checkCargoClass(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

function checkQuantity2(rec: Partial<BrokerTariff>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

