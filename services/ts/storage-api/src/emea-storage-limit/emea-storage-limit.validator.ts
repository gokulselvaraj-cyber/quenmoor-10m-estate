// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-limit - after the broker amends the slip

import { EmeaStorageLimit } from './emea-storage-limit.model';

function checkLimitNo(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaStorageLimit>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateEmeaStorageLimit(rec: Partial<EmeaStorageLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkStorageRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  checkContactEmail(rec, errors);
  checkBrokerRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

