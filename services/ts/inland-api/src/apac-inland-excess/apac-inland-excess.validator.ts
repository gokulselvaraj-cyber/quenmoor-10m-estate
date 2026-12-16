// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-excess - when the vessel changes flag

import { ApacInlandExcess } from './apac-inland-excess.model';

function checkExcessNo(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRemarks(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPriority(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkRatePct(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLineCount(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandExcess>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacInlandExcess(rec: Partial<ApacInlandExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkInlandRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRemarks(rec, errors);
  checkPriority(rec, errors);
  checkRatePct(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

