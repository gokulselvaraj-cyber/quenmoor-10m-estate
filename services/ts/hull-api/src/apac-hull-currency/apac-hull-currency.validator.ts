// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-currency - after the broker amends the slip

import { ApacHullCurrency } from './apac-hull-currency.model';

function checkCurrencyNo(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ApacHullCurrency>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacHullCurrency(rec: Partial<ApacHullCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkHullRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkCargoClass(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkQuantity(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

