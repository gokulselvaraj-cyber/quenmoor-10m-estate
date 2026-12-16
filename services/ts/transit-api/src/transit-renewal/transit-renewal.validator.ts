// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-renewal - for the claims handler queue

import { TransitRenewal } from './transit-renewal.model';

function checkRenewalNo(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<TransitRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkStatusCode(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLineCount(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkContactEmail(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateTransitRenewal(rec: Partial<TransitRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkTransitRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  checkLineCount(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

function checkRenewalNo2(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkUpdatedTs2(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkApprovedFlag2(rec: Partial<TransitRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkStatusCode2(rec: Partial<TransitRenewal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkApprovedFlag3(rec: Partial<TransitRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

