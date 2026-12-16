// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-currency - once the treaty year rolls over

import { EmeaInlandCurrency } from './emea-inland-currency.model';

function checkCurrencyNo(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaInlandCurrency>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateEmeaInlandCurrency(rec: Partial<EmeaInlandCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

