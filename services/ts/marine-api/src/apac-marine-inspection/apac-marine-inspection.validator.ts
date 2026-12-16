// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-inspection - when the surveyor report arrives

import { ApacMarineInspection } from './apac-marine-inspection.model';

function checkInspectionNo(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacMarineInspection>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacMarineInspection(rec: Partial<ApacMarineInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkMarineRef(rec, errors);
  checkSumInsured(rec, errors);
  checkGrossAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

