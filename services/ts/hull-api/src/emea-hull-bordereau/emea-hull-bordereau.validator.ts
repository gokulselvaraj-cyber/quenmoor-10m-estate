// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-bordereau - for the quarter-end accrual

import { EmeaHullBordereau } from './emea-hull-bordereau.model';

function checkBordereauNo(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaHullBordereau>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaHullBordereau(rec: Partial<EmeaHullBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkHullRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkSumInsured(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkEffectiveDate(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

