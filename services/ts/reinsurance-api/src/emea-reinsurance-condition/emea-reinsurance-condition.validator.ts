// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-condition - for the claims handler queue

import { EmeaReinsuranceCondition } from './emea-reinsurance-condition.model';

function checkConditionNo(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaReinsuranceCondition>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaReinsuranceCondition(rec: Partial<EmeaReinsuranceCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLineCount(rec, errors);
  checkPerilCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContactEmail(rec, errors);
  checkTaxAmount(rec, errors);
  checkPriority(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

