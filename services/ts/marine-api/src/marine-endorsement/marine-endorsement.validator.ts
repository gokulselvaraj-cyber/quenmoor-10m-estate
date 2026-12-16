// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-endorsement - after the broker amends the slip

import { MarineEndorsement } from './marine-endorsement.model';

function checkEndorsementNo(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<MarineEndorsement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTreatyRef(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLineCount(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<MarineEndorsement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateMarineEndorsement(rec: Partial<MarineEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkMarineRef(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  checkTreatyRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkLineCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

