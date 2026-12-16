// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-clause - so finance can reconcile

import { EmeaHullClause } from './emea-hull-clause.model';

function checkClauseNo(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaHullClause>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaHullClause>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaHullClause(rec: Partial<EmeaHullClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkHullRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPortOfLoading(rec, errors);
  checkNetAmount(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

