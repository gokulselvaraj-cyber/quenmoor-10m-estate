// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-excess - for sanction screening

import { EmeaOffshoreExcess } from './emea-offshore-excess.model';

function checkExcessNo(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreExcess>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

export function validateEmeaOffshoreExcess(rec: Partial<EmeaOffshoreExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkRemarks(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkLienFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkSumInsured(rec, errors);
  return errors;
}

