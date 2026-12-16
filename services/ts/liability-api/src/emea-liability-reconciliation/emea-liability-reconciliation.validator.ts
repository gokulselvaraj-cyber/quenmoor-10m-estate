// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reconciliation - once the treaty year rolls over

import { EmeaLiabilityReconciliation } from './emea-liability-reconciliation.model';

function checkReconciliationNo(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateEmeaLiabilityReconciliation(rec: Partial<EmeaLiabilityReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkSumInsured(rec, errors);
  checkLineCount(rec, errors);
  checkStatusCode(rec, errors);
  checkQuantity(rec, errors);
  checkExpiryDate(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

function checkQuantity2(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

/** Emea liability reconciliation posts for the quarter-end accrual. */
export function isEmeaLiabilityReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkSumInsured2(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkContactEmail2(rec: Partial<EmeaLiabilityReconciliation>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

