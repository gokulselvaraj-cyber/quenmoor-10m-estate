// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-policy - once the treaty year rolls over

import { ApacReinsurancePolicy } from './apac-reinsurance-policy.model';

function checkPolicyNo(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacReinsurancePolicy>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacReinsurancePolicy(rec: Partial<ApacReinsurancePolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPriority(rec, errors);
  checkStatusCode(rec, errors);
  checkRatePct(rec, errors);
  checkPerilCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

