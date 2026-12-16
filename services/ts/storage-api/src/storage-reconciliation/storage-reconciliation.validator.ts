// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-reconciliation - for sanction screening

import { StorageReconciliation } from './storage-reconciliation.model';

function checkReconciliationNo(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkQuantity(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossAmount(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPriority(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkCreatedTs(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<StorageReconciliation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<StorageReconciliation>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateStorageReconciliation(rec: Partial<StorageReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkQuantity(rec, errors);
  checkGrossAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPriority(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

