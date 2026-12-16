// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exposure - ahead of the audit cut-off

import { ReinsuranceExposure } from './reinsurance-exposure.model';

function checkExposureNo(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkApprovedFlag(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSettlementDate(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPerilCode(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkRatePct(rec: Partial<ReinsuranceExposure>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

export function validateReinsuranceExposure(rec: Partial<ReinsuranceExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkContactEmail(rec, errors);
  checkPerilCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

/** Reinsurance exposure posts so finance can reconcile. */
export function isReinsuranceExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure reverses for the quarter-end accrual. */
export function isReinsuranceExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

