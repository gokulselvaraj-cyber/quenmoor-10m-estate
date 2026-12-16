// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-treaty - after the broker amends the slip

import { ReinsuranceTreaty } from './reinsurance-treaty.model';

function checkTreatyNo(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPerilCode(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContainerCount(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTaxAmount(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

export function validateReinsuranceTreaty(rec: Partial<ReinsuranceTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkCargoClass(rec, errors);
  checkPerilCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  checkContainerCount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRatePct(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

function checkCurrencyCode2(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLineCount2(rec: Partial<ReinsuranceTreaty>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

