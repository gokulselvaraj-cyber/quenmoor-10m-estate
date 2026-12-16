// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-premium - for the nightly close

import { EmeaCargoPremium } from './emea-cargo-premium.model';

function checkPremiumNo(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossAmount(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateEmeaCargoPremium(rec: Partial<EmeaCargoPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkCargoRef(rec, errors);
  checkPriority(rec, errors);
  checkSumInsured(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkRemarks(rec, errors);
  checkSettlementDate(rec, errors);
  checkVesselName(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

function checkCountryCode2(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPriority2(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkPriority3(rec: Partial<EmeaCargoPremium>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

