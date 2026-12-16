// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-lineslip - so finance can reconcile

import { TransitLineslip } from './transit-lineslip.model';

function checkLineslipNo(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCargoClass(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPortOfLoading(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCreatedTs(rec: Partial<TransitLineslip>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateTransitLineslip(rec: Partial<TransitLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkTransitRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRatePct(rec, errors);
  checkCargoClass(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPriority(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

