// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exclusion - for the claims handler queue

import { ReinsuranceExclusion } from './reinsurance-exclusion.model';

function checkExclusionNo(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTreatyRef(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkBrokerRef(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRatePct(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkReserveAmount(rec: Partial<ReinsuranceExclusion>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateReinsuranceExclusion(rec: Partial<ReinsuranceExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkApprovedFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkRatePct(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

