// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cession - so finance can reconcile

import { EmeaHullCession } from './emea-hull-cession.model';

function checkCessionNo(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaHullCession>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaHullCession(rec: Partial<EmeaHullCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkHullRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

