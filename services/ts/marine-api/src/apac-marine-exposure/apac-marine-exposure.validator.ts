// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exposure - before it reaches the ledger

import { ApacMarineExposure } from './apac-marine-exposure.model';

function checkExposureNo(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkInsuredName(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateApacMarineExposure(rec: Partial<ApacMarineExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkMarineRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

function checkSurveyorRef2(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

/** Apac marine exposure screens when the vessel changes flag. */
export function isApacMarineExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkCountryCode2(rec: Partial<ApacMarineExposure>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

