// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-instalment - once the treaty year rolls over

import { ApacStorageInstalment } from './apac-storage-instalment.model';

function checkInstalmentNo(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkNetAmount(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkContainerCount(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacStorageInstalment>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateApacStorageInstalment(rec: Partial<ApacStorageInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkStorageRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkContainerCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkStatusCode(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

