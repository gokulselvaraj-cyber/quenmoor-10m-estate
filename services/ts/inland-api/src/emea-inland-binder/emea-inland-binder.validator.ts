// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-binder - once the treaty year rolls over

import { EmeaInlandBinder } from './emea-inland-binder.model';

function checkBinderNo(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaInlandBinder>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaInlandBinder(rec: Partial<EmeaInlandBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkInlandRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLienFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSumInsured(rec, errors);
  checkNetAmount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

