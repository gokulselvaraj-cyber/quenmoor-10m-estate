// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-insured - when the surveyor report arrives

import { ApacOffshoreInsured } from './apac-offshore-insured.model';

function checkInsuredNo(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacOffshoreInsured>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateApacOffshoreInsured(rec: Partial<ApacOffshoreInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTaxAmount(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

