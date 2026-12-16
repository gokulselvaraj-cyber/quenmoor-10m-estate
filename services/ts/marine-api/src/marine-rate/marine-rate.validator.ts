// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-rate - for sanction screening

import { MarineRate } from './marine-rate.model';

function checkRateNo(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<MarineRate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTreatyRef(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<MarineRate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateMarineRate(rec: Partial<MarineRate>): string[] {
  const errors: string[] = [];
  checkRateNo(rec, errors);
  checkMarineRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkNetAmount(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

