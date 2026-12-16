// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-hold - when the surveyor report arrives

import { EmeaLiabilityHold } from './emea-liability-hold.model';

function checkHoldNo(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPriority(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityHold>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaLiabilityHold(rec: Partial<EmeaLiabilityHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkPriority(rec, errors);
  checkStatusCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkRatePct(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

