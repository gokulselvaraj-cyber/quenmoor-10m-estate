// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exclusion - for the nightly close

import { ApacCargoExclusion } from './apac-cargo-exclusion.model';

function checkExclusionNo(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

export function validateApacCargoExclusion(rec: Partial<ApacCargoExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkCargoRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkBrokerRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkNetAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<ApacCargoExclusion>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

