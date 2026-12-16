// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-coverage - for the claims handler queue

import { EmeaOffshoreCoverage } from './emea-offshore-coverage.model';

function checkCoverageNo(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkQuantity(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreCoverage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateEmeaOffshoreCoverage(rec: Partial<EmeaOffshoreCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkCountryCode(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

