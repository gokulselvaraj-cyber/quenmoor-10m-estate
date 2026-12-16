// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exclusion - before it reaches the ledger

import { EmeaProjectExclusion } from './emea-project-exclusion.model';

function checkExclusionNo(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<EmeaProjectExclusion>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaProjectExclusion(rec: Partial<EmeaProjectExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkProjectRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkExpiryDate(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

