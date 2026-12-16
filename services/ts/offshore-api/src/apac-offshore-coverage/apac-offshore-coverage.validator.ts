// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-coverage - for the nightly close

import { ApacOffshoreCoverage } from './apac-offshore-coverage.model';

function checkCoverageNo(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkRemarks(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPerilCode(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkNetAmount(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVoyageRef(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacOffshoreCoverage>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateApacOffshoreCoverage(rec: Partial<ApacOffshoreCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkRemarks(rec, errors);
  checkPerilCode(rec, errors);
  checkVesselName(rec, errors);
  checkNetAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

