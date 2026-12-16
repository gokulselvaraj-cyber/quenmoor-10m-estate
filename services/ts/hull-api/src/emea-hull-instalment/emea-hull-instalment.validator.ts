// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-instalment - for sanction screening

import { EmeaHullInstalment } from './emea-hull-instalment.model';

function checkInstalmentNo(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaHullInstalment>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateEmeaHullInstalment(rec: Partial<EmeaHullInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkHullRef(rec, errors);
  checkInsuredName(rec, errors);
  checkVoyageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

