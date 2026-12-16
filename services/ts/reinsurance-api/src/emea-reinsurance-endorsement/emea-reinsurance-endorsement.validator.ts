// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-endorsement - for sanction screening

import { EmeaReinsuranceEndorsement } from './emea-reinsurance-endorsement.model';

function checkEndorsementNo(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceEndorsement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateEmeaReinsuranceEndorsement(rec: Partial<EmeaReinsuranceEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCargoClass(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkLineCount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkStatusCode(rec, errors);
  checkSumInsured(rec, errors);
  checkContainerCount(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

