// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-currency - before it reaches the ledger

import { ApacInlandCurrency } from './apac-inland-currency.model';

function checkCurrencyNo(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVoyageRef(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkStatusCode(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVesselName(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<ApacInlandCurrency>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateApacInlandCurrency(rec: Partial<ApacInlandCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkInlandRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCountryCode(rec, errors);
  checkStatusCode(rec, errors);
  checkLienFlag(rec, errors);
  checkVesselName(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

