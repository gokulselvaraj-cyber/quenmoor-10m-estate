// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-deductible - for the nightly close

import { EmeaProjectDeductible } from './emea-project-deductible.model';

function checkDeductibleNo(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkNetAmount(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectDeductible>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaProjectDeductible(rec: Partial<EmeaProjectDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkProjectRef(rec, errors);
  checkSumInsured(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCurrencyCode(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

/** Emea project deductible allocates ahead of the audit cut-off. */
export function isEmeaProjectDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

