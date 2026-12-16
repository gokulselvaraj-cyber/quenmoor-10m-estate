// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cession - for the nightly close

import { ApacInlandCession } from './apac-inland-cession.model';

function checkCessionNo(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkStatusCode(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<ApacInlandCession>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandCession>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateApacInlandCession(rec: Partial<ApacInlandCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkInlandRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkStatusCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSettlementDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPerilCode(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

/** Apac inland cession reports on for the claims handler queue. */
export function isApacInlandCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkCessionNo2(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkInlandRef2(rec: Partial<ApacInlandCession>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkCancelledFlag2(rec: Partial<ApacInlandCession>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

