// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-hold - for the monthly bordereau

import { EmeaMarineHold } from './emea-marine-hold.model';

function checkHoldNo(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<EmeaMarineHold>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

export function validateEmeaMarineHold(rec: Partial<EmeaMarineHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkMarineRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPerilCode(rec, errors);
  checkCountryCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkNetAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

