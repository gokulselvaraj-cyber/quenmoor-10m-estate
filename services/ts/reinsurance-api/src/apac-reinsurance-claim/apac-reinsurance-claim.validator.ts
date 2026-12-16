// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-claim - for the quarter-end accrual

import { ApacReinsuranceClaim } from './apac-reinsurance-claim.model';

function checkClaimNo(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkQuantity(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkLineCount(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacReinsuranceClaim>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateApacReinsuranceClaim(rec: Partial<ApacReinsuranceClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkContainerCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkQuantity(rec, errors);
  checkLineCount(rec, errors);
  checkStatusCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

