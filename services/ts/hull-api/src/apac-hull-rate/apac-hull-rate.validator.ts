// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-rate - for the claims handler queue

import { ApacHullRate } from './apac-hull-rate.model';

function checkRateNo(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkLineCount(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacHullRate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateApacHullRate(rec: Partial<ApacHullRate>): string[] {
  const errors: string[] = [];
  checkRateNo(rec, errors);
  checkHullRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkReserveAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkRatePct(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkLineCount(rec, errors);
  checkSumInsured(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

