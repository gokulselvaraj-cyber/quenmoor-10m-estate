// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-currency - so finance can reconcile

import { ApacTransitCurrency } from './apac-transit-currency.model';

function checkCurrencyNo(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacTransitCurrency>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateApacTransitCurrency(rec: Partial<ApacTransitCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkTransitRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkPerilCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkCreatedBy(rec, errors);
  checkTreatyRef(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

