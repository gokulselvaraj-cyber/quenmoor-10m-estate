// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-bordereau - after the broker amends the slip

import { ApacReinsuranceBordereau } from './apac-reinsurance-bordereau.model';

function checkBordereauNo(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRemarks(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLineCount(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateApacReinsuranceBordereau(rec: Partial<ApacReinsuranceBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRemarks(rec, errors);
  checkLineCount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkRatePct(rec, errors);
  checkCountryCode(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<ApacReinsuranceBordereau>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

