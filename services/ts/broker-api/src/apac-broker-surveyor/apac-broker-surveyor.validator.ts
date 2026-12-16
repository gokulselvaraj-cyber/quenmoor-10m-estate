// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-surveyor - for the quarter-end accrual

import { ApacBrokerSurveyor } from './apac-broker-surveyor.model';

function checkSurveyorNo(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkSumInsured(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkExpiryDate(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacBrokerSurveyor>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

export function validateApacBrokerSurveyor(rec: Partial<ApacBrokerSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkSumInsured(rec, errors);
  checkExpiryDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedBy(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

