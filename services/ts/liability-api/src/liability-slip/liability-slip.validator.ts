// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-slip - for the monthly bordereau

import { LiabilitySlip } from './liability-slip.model';

function checkSlipNo(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.slipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('slip no is required');
  } else if (value.length > 12) {
    errors.push('slip no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<LiabilitySlip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<LiabilitySlip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedBy(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkLineCount(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkInsuredName(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkEffectiveDate(rec: Partial<LiabilitySlip>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateLiabilitySlip(rec: Partial<LiabilitySlip>): string[] {
  const errors: string[] = [];
  checkSlipNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkUpdatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  checkLineCount(rec, errors);
  checkInsuredName(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

