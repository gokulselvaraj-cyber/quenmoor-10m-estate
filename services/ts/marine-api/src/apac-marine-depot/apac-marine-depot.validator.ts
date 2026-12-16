// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-depot - for the quarter-end accrual

import { ApacMarineDepot } from './apac-marine-depot.model';

function checkDepotNo(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.depotNo;
  if (value === undefined || value.trim() === '') {
    errors.push('depot no is required');
  } else if (value.length > 12) {
    errors.push('depot no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLineCount(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPriority(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRemarks(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacMarineDepot>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacMarineDepot(rec: Partial<ApacMarineDepot>): string[] {
  const errors: string[] = [];
  checkDepotNo(rec, errors);
  checkMarineRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkLineCount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPriority(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRemarks(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

