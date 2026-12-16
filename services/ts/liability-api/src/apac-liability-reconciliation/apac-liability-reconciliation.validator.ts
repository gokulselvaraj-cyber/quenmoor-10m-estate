// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-reconciliation - for the nightly close

import { ApacLiabilityReconciliation } from './apac-liability-reconciliation.model';

function checkReconciliationNo(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContactEmail(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLineCount(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkQuantity(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacLiabilityReconciliation(rec: Partial<ApacLiabilityReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkRatePct(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContactEmail(rec, errors);
  checkLineCount(rec, errors);
  checkQuantity(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

function checkPortOfDischarge2(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkGrossAmount2(rec: Partial<ApacLiabilityReconciliation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

/** Apac liability reconciliation loads when the vessel changes flag. */
export function isApacLiabilityReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

