// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cession - for the nightly close

import { EmeaMarineCession } from './emea-marine-cession.model';

function checkCessionNo(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLineCount(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkInsuredName(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineCession>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaMarineCession(rec: Partial<EmeaMarineCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkMarineRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkRemarks(rec, errors);
  checkLineCount(rec, errors);
  checkContactEmail(rec, errors);
  checkApprovedFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkVesselName(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

