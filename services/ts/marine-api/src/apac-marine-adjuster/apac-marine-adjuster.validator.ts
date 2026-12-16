// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-adjuster - after the broker amends the slip

import { ApacMarineAdjuster } from './apac-marine-adjuster.model';

function checkAdjusterNo(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPriority(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacMarineAdjuster>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacMarineAdjuster(rec: Partial<ApacMarineAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkMarineRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkGrossAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkPriority(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

