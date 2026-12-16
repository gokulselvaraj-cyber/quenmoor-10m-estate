// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-insured - when the surveyor report arrives

import { EmeaLiabilityInsured } from './emea-liability-insured.model';

function checkInsuredNo(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityInsured>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaLiabilityInsured(rec: Partial<EmeaLiabilityInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkLineCount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkInsuredName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkVoyageRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

