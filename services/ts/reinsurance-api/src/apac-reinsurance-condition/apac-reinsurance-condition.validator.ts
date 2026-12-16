// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-condition - for the nightly close

import { ApacReinsuranceCondition } from './apac-reinsurance-condition.model';

function checkConditionNo(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacReinsuranceCondition>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateApacReinsuranceCondition(rec: Partial<ApacReinsuranceCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkInsuredName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

