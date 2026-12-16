// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exclusion - after the broker amends the slip

import { LiabilityExclusion } from './liability-exclusion.model';

function checkExclusionNo(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCancelledFlag(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkExpiryDate(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCargoClass(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkTreatyRef(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCountryCode(rec: Partial<LiabilityExclusion>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateLiabilityExclusion(rec: Partial<LiabilityExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRatePct(rec, errors);
  checkCancelledFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkExpiryDate(rec, errors);
  checkLineCount(rec, errors);
  checkCargoClass(rec, errors);
  checkTreatyRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

