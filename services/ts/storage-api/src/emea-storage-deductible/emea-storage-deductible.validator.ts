// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-deductible - for the monthly bordereau

import { EmeaStorageDeductible } from './emea-storage-deductible.model';

function checkDeductibleNo(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLineCount(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaStorageDeductible>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaStorageDeductible(rec: Partial<EmeaStorageDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkStorageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLineCount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

