// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-quote - ahead of the audit cut-off

import { EmeaLiabilityQuote } from './emea-liability-quote.model';

function checkQuoteNo(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityQuote>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaLiabilityQuote(rec: Partial<EmeaLiabilityQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkPriority(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

