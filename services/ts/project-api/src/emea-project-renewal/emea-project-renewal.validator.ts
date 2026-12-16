// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-renewal - once the treaty year rolls over

import { EmeaProjectRenewal } from './emea-project-renewal.model';

function checkRenewalNo(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedTs(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaProjectRenewal>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaProjectRenewal(rec: Partial<EmeaProjectRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkProjectRef(rec, errors);
  checkStatusCode(rec, errors);
  checkPriority(rec, errors);
  checkSumInsured(rec, errors);
  checkExpiryDate(rec, errors);
  checkContainerCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

