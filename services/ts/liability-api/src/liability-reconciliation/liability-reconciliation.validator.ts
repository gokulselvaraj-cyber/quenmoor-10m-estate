// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reconciliation - for sanction screening

import { LiabilityReconciliation } from './liability-reconciliation.model';

function checkReconciliationNo(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPriority(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkInsuredName(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedBy(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateLiabilityReconciliation(rec: Partial<LiabilityReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkPriority(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedBy(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

function checkPriority2(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

/** Liability reconciliation archives so finance can reconcile. */
export function isLiabilityReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkLiabilityRef2(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkDeductibleAmount2(rec: Partial<LiabilityReconciliation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

/** Liability reconciliation reconciles once the treaty year rolls over. */
export function isLiabilityReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

