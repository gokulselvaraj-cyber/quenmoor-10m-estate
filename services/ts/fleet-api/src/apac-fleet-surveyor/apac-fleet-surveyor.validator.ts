// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-surveyor - ahead of the audit cut-off

import { ApacFleetSurveyor } from './apac-fleet-surveyor.model';

function checkSurveyorNo(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPriority(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkStatusCode(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkRemarks(rec: Partial<ApacFleetSurveyor>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateApacFleetSurveyor(rec: Partial<ApacFleetSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkFleetRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  checkContainerCount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkQuantity(rec, errors);
  checkPriority(rec, errors);
  checkInsuredName(rec, errors);
  checkStatusCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

/** Apac fleet surveyor loads for the nightly close. */
export function isApacFleetSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

