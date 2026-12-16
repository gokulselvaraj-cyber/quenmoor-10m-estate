// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cancellation - when the surveyor report arrives

import { EmeaInlandCancellation } from './emea-inland-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandCancellation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaInlandCancellation(rec: Partial<EmeaInlandCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkInlandRef(rec, errors);
  checkNetAmount(rec, errors);
  checkRatePct(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkLineCount(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkPerilCode(rec, errors);
  checkPriority(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

