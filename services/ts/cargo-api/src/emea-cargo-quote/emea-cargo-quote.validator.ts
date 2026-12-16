// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-quote - after the broker amends the slip

import { EmeaCargoQuote } from './emea-cargo-quote.model';

function checkQuoteNo(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaCargoQuote>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaCargoQuote(rec: Partial<EmeaCargoQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkCargoRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkRatePct(rec, errors);
  checkExpiryDate(rec, errors);
  checkLineCount(rec, errors);
  checkVesselName(rec, errors);
  checkGrossAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

