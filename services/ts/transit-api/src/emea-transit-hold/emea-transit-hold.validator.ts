// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-hold - for the quarter-end accrual

import { EmeaTransitHold } from './emea-transit-hold.model';

function checkHoldNo(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRatePct(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaTransitHold>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaTransitHold(rec: Partial<EmeaTransitHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkTransitRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRatePct(rec, errors);
  checkReserveAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkRemarks(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

