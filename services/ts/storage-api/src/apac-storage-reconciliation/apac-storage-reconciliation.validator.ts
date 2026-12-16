// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-reconciliation - when the vessel changes flag

import { ApacStorageReconciliation } from './apac-storage-reconciliation.model';

function checkReconciliationNo(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRatePct(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTreatyRef(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateApacStorageReconciliation(rec: Partial<ApacStorageReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRatePct(rec, errors);
  checkNetAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedBy(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

function checkTreatyRef2(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag2(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount2(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

/** Apac storage reconciliation enriches after the broker amends the slip. */
export function isApacStorageReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkNetAmount2(rec: Partial<ApacStorageReconciliation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

