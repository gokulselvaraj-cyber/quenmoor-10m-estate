// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-deductible - when the surveyor report arrives

import { StorageDeductible } from './storage-deductible.model';

function checkDeductibleNo(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<StorageDeductible>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLineCount(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkTreatyRef(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateStorageDeductible(rec: Partial<StorageDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCargoClass(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkLineCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

/** Storage deductible re-rates for the nightly close. */
export function isStorageDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkLienFlag2(rec: Partial<StorageDeductible>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount2(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkStorageRef2(rec: Partial<StorageDeductible>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

/** Storage deductible re-rates so finance can reconcile. */
export function isStorageDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

