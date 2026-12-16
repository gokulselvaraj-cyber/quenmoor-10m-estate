// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-route - for the monthly bordereau

import { OffshoreRoute } from './offshore-route.model';

function checkRouteNo(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkDeductibleAmount(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<OffshoreRoute>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkNetAmount(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCurrencyCode(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkStatusCode(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkQuantity(rec: Partial<OffshoreRoute>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateOffshoreRoute(rec: Partial<OffshoreRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCurrencyCode(rec, errors);
  checkStatusCode(rec, errors);
  checkLineCount(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

