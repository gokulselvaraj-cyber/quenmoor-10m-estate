// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-binder - before it reaches the ledger

import { ApacMarineBinder } from './apac-marine-binder.model';

function checkBinderNo(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkExpiryDate(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateApacMarineBinder(rec: Partial<ApacMarineBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkMarineRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkExpiryDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

function checkExpiryDate2(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkExpiryDate3(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContactEmail2(rec: Partial<ApacMarineBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

