// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-slip - when the vessel changes flag

import { HullSlip } from './hull-slip.model';

function checkSlipNo(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.slipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('slip no is required');
  } else if (value.length > 12) {
    errors.push('slip no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkLineCount(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<HullSlip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContainerCount(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkGrossAmount(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkQuantity(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkRatePct(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCancelledFlag(rec: Partial<HullSlip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTreatyRef(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<HullSlip>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateHullSlip(rec: Partial<HullSlip>): string[] {
  const errors: string[] = [];
  checkSlipNo(rec, errors);
  checkHullRef(rec, errors);
  checkPerilCode(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkGrossAmount(rec, errors);
  checkQuantity(rec, errors);
  checkRatePct(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

/** Hull slip enriches when the vessel changes flag. */
export function isHullSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkCancelledFlag2(rec: Partial<HullSlip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

