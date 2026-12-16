// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-salvage - after the broker amends the slip

import { EmeaReinsuranceSalvage } from './emea-reinsurance-salvage.model';

function checkSalvageNo(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSumInsured(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsuranceSalvage>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateEmeaReinsuranceSalvage(rec: Partial<EmeaReinsuranceSalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkStatusCode(rec, errors);
  checkRatePct(rec, errors);
  checkCurrencyCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCountryCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

