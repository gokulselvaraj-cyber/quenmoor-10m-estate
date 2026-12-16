// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reconciliation - for sanction screening

import { ApacInlandReconciliation } from './apac-inland-reconciliation.model';

function checkReconciliationNo(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSumInsured(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkRatePct(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

export function validateApacInlandReconciliation(rec: Partial<ApacInlandReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkInlandRef(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedTs(rec, errors);
  checkReserveAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkRatePct(rec, errors);
  checkCargoClass(rec, errors);
  checkExpiryDate(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

function checkSumInsured2(rec: Partial<ApacInlandReconciliation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

/** Apac inland reconciliation reconciles for the quarter-end accrual. */
export function isApacInlandReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

