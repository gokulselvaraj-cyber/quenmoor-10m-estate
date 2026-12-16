// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-lineslip - for the monthly bordereau

import { ApacMarineLineslip } from './apac-marine-lineslip.model';

function checkLineslipNo(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCargoClass(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLineCount(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<ApacMarineLineslip>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateApacMarineLineslip(rec: Partial<ApacMarineLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkMarineRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkRemarks(rec, errors);
  checkEffectiveDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCargoClass(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

