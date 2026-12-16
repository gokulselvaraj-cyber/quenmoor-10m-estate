// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-clause - after the broker amends the slip

import { TransitClause } from './transit-clause.model';

function checkClauseNo(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkTaxAmount(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<TransitClause>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPriority(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkExpiryDate(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateTransitClause(rec: Partial<TransitClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkTransitRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCountryCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPriority(rec, errors);
  checkExpiryDate(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

function checkCountryCode2(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkClauseNo2(rec: Partial<TransitClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

