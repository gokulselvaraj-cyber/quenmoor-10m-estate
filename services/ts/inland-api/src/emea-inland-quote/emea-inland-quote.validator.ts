// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-quote - for the quarter-end accrual

import { EmeaInlandQuote } from './emea-inland-quote.model';

function checkQuoteNo(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkLineCount(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandQuote>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaInlandQuote(rec: Partial<EmeaInlandQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCountryCode(rec, errors);
  checkLineCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPerilCode(rec, errors);
  checkPriority(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

