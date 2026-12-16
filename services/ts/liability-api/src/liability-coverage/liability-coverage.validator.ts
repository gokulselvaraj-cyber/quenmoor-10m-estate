// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-coverage - for the monthly bordereau

import { LiabilityCoverage } from './liability-coverage.model';

function checkCoverageNo(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkEffectiveDate(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkStatusCode(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkBrokerRef(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCancelledFlag(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<LiabilityCoverage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateLiabilityCoverage(rec: Partial<LiabilityCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRemarks(rec, errors);
  checkStatusCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

