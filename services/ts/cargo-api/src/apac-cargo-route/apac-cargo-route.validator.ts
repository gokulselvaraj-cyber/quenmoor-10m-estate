// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-route - when the vessel changes flag

import { ApacCargoRoute } from './apac-cargo-route.model';

function checkRouteNo(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkQuantity(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkPriority(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSumInsured(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkRatePct(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacCargoRoute>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateApacCargoRoute(rec: Partial<ApacCargoRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkCargoRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkQuantity(rec, errors);
  checkPriority(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkRatePct(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

