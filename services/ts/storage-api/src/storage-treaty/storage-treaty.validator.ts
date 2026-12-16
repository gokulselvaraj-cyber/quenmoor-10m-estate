// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-treaty - when the surveyor report arrives

import { StorageTreaty } from './storage-treaty.model';

function checkTreatyNo(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPriority(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkApprovedFlag(rec: Partial<StorageTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTreatyRef(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<StorageTreaty>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateStorageTreaty(rec: Partial<StorageTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkStorageRef(rec, errors);
  checkInsuredName(rec, errors);
  checkPriority(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

