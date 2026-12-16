// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-adjuster - for sanction screening

import { EmeaCargoAdjuster } from './emea-cargo-adjuster.model';

function checkAdjusterNo(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaCargoAdjuster>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateEmeaCargoAdjuster(rec: Partial<EmeaCargoAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkCargoRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCargoClass(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

