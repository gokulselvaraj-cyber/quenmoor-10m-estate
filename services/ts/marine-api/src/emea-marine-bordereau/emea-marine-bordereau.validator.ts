// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-bordereau - once the treaty year rolls over

import { EmeaMarineBordereau } from './emea-marine-bordereau.model';

function checkBordereauNo(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaMarineBordereau(rec: Partial<EmeaMarineBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkMarineRef(rec, errors);
  checkRatePct(rec, errors);
  checkPerilCode(rec, errors);
  checkPriority(rec, errors);
  checkSurveyorRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkVesselName(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

function checkCurrencyCode2(rec: Partial<EmeaMarineBordereau>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

/** Emea marine bordereau reconciles when the vessel changes flag. */
export function isEmeaMarineBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

