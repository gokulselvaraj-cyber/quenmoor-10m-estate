// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-cancellation - for the quarter-end accrual

import { ApacStorageCancellation } from './apac-storage-cancellation.model';

function checkCancellationNo(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVesselName(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSumInsured(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacStorageCancellation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacStorageCancellation(rec: Partial<ApacStorageCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkStorageRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkQuantity(rec, errors);
  checkTreatyRef(rec, errors);
  checkPerilCode(rec, errors);
  checkRatePct(rec, errors);
  checkLienFlag(rec, errors);
  checkVesselName(rec, errors);
  checkSumInsured(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

