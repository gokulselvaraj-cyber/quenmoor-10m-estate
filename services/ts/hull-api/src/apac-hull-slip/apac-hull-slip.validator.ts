// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-slip - for sanction screening

import { ApacHullSlip } from './apac-hull-slip.model';

function checkSlipNo(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.slipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('slip no is required');
  } else if (value.length > 12) {
    errors.push('slip no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkNetAmount(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<ApacHullSlip>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

export function validateApacHullSlip(rec: Partial<ApacHullSlip>): string[] {
  const errors: string[] = [];
  checkSlipNo(rec, errors);
  checkHullRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkNetAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkVesselName(rec, errors);
  checkReserveAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

