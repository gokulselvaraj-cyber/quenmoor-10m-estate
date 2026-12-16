// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-recovery - for sanction screening

import { ReinsuranceRecovery } from './reinsurance-recovery.model';

function checkRecoveryNo(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPriority(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkLineCount(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkVesselName(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkInsuredName(rec: Partial<ReinsuranceRecovery>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateReinsuranceRecovery(rec: Partial<ReinsuranceRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkPriority(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkVesselName(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

