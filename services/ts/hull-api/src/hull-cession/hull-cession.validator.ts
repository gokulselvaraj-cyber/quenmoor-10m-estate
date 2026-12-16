// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-cession - when the vessel changes flag

import { HullCession } from './hull-cession.model';

function checkCessionNo(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPerilCode(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<HullCession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTaxAmount(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<HullCession>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPriority(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkGrossAmount(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

export function validateHullCession(rec: Partial<HullCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkHullRef(rec, errors);
  checkRemarks(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPriority(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

function checkCessionNo2(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkApprovedFlag2(rec: Partial<HullCession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPriority2(rec: Partial<HullCession>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

