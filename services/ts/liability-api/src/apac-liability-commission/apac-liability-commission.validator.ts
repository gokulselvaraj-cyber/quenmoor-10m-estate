// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-commission - when the surveyor report arrives

import { ApacLiabilityCommission } from './apac-liability-commission.model';

function checkCommissionNo(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkBrokerRef(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkContainerCount(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacLiabilityCommission>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

export function validateApacLiabilityCommission(rec: Partial<ApacLiabilityCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkContactEmail(rec, errors);
  checkGrossAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkContainerCount(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

