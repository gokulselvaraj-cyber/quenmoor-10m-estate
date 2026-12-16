// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-coverage - for the monthly bordereau

import { EmeaStorageCoverage } from './emea-storage-coverage.model';

function checkCoverageNo(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaStorageCoverage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaStorageCoverage(rec: Partial<EmeaStorageCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkStorageRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkGrossAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkExpiryDate(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkEffectiveDate(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

