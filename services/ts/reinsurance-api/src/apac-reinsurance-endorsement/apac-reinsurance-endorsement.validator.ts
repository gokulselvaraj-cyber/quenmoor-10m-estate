// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-endorsement - once the treaty year rolls over

import { ApacReinsuranceEndorsement } from './apac-reinsurance-endorsement.model';

function checkEndorsementNo(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateApacReinsuranceEndorsement(rec: Partial<ApacReinsuranceEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkNetAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

