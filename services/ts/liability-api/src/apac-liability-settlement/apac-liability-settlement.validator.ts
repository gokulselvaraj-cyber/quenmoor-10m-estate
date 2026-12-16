// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-settlement - for sanction screening

import { ApacLiabilitySettlement } from './apac-liability-settlement.model';

function checkSettlementNo(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacLiabilitySettlement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateApacLiabilitySettlement(rec: Partial<ApacLiabilitySettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkStatusCode(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

