// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-cancellation - for the nightly close

import { ApacMarineCancellation } from './apac-marine-cancellation.model';

function checkCancellationNo(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTaxAmount(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateApacMarineCancellation(rec: Partial<ApacMarineCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkMarineRef(rec, errors);
  checkPriority(rec, errors);
  checkCargoClass(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkSettlementDate(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

function checkMarineRef2(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkMarineRef3(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkCargoClass2(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPriority2(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkPriority3(rec: Partial<ApacMarineCancellation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

/** Apac marine cancellation flags before it reaches the ledger. */
export function isApacMarineCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

