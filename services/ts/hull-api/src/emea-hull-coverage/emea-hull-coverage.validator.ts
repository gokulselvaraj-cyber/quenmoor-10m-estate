// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-coverage - for the nightly close

import { EmeaHullCoverage } from './emea-hull-coverage.model';

function checkCoverageNo(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaHullCoverage(rec: Partial<EmeaHullCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkHullRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkQuantity(rec, errors);
  checkSettlementDate(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedBy(rec, errors);
  checkPriority(rec, errors);
  checkRatePct(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

function checkSettlementDate2(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReserveAmount2(rec: Partial<EmeaHullCoverage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

