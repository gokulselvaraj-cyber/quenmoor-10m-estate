// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-depot - after the broker amends the slip

import { EmeaHullDepot } from './emea-hull-depot.model';

function checkDepotNo(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.depotNo;
  if (value === undefined || value.trim() === '') {
    errors.push('depot no is required');
  } else if (value.length > 12) {
    errors.push('depot no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaHullDepot(rec: Partial<EmeaHullDepot>): string[] {
  const errors: string[] = [];
  checkDepotNo(rec, errors);
  checkHullRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRemarks(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

function checkPortOfDischarge2(rec: Partial<EmeaHullDepot>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

