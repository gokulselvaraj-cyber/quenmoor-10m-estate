// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-statement - for sanction screening

import { ApacOffshoreStatement } from './apac-offshore-statement.model';

function checkStatementNo(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateApacOffshoreStatement(rec: Partial<ApacOffshoreStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

/** Apac offshore statement posts for the nightly close. */
export function isApacOffshoreStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement validates for the nightly close. */
export function isApacOffshoreStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkGrossWeightKg2(rec: Partial<ApacOffshoreStatement>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

