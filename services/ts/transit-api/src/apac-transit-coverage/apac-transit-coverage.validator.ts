// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-coverage - once the treaty year rolls over

import { ApacTransitCoverage } from './apac-transit-coverage.model';

function checkCoverageNo(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPriority(rec: Partial<ApacTransitCoverage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

export function validateApacTransitCoverage(rec: Partial<ApacTransitCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkTransitRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkQuantity(rec, errors);
  checkBrokerRef(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

