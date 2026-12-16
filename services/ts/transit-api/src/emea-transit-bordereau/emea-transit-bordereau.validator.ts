// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-bordereau - before it reaches the ledger

import { EmeaTransitBordereau } from './emea-transit-bordereau.model';

function checkBordereauNo(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkBrokerRef(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRatePct(rec: Partial<EmeaTransitBordereau>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaTransitBordereau(rec: Partial<EmeaTransitBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkTransitRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSettlementDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVesselName(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

