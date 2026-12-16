// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-treaty - when the vessel changes flag

import { EmeaMarineTreaty } from './emea-marine-treaty.model';

function checkTreatyNo(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateEmeaMarineTreaty(rec: Partial<EmeaMarineTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkMarineRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCurrencyCode2(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkTreatyRef2(rec: Partial<EmeaMarineTreaty>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

