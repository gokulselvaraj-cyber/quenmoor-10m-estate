// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-surveyor - before it reaches the ledger

import { ApacInlandSurveyor } from './apac-inland-surveyor.model';

function checkSurveyorNo(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateApacInlandSurveyor(rec: Partial<ApacInlandSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkInlandRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

function checkInlandRef2(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkUpdatedTs2(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkUpdatedTs3(rec: Partial<ApacInlandSurveyor>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

