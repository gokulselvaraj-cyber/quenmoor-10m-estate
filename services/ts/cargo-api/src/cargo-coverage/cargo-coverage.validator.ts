// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-coverage - after the broker amends the slip

import { CargoCoverage } from './cargo-coverage.model';

function checkCoverageNo(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVesselName(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkContainerCount(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<CargoCoverage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkInsuredName(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkRemarks(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkGrossAmount(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<CargoCoverage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<CargoCoverage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateCargoCoverage(rec: Partial<CargoCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkCargoRef(rec, errors);
  checkContactEmail(rec, errors);
  checkVesselName(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkRemarks(rec, errors);
  checkGrossAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

