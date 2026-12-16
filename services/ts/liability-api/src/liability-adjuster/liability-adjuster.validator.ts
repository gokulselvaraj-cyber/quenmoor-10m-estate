// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-adjuster - before it reaches the ledger

import { LiabilityAdjuster } from './liability-adjuster.model';

function checkAdjusterNo(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkLineCount(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedBy(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRemarks(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkQuantity(rec: Partial<LiabilityAdjuster>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

export function validateLiabilityAdjuster(rec: Partial<LiabilityAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkLienFlag(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedBy(rec, errors);
  checkPerilCode(rec, errors);
  checkRemarks(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

