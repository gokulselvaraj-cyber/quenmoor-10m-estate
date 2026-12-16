// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-voyage - for sanction screening

import { StorageVoyage } from './storage-voyage.model';

function checkVoyageNo(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<StorageVoyage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkInsuredName(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVoyageRef(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLineCount(rec: Partial<StorageVoyage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<StorageVoyage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateStorageVoyage(rec: Partial<StorageVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkStorageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkVoyageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

