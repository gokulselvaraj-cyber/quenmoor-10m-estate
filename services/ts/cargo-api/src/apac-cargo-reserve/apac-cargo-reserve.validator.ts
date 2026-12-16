// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-reserve - so finance can reconcile

import { ApacCargoReserve } from './apac-cargo-reserve.model';

function checkReserveNo(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPriority(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateApacCargoReserve(rec: Partial<ApacCargoReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkCargoRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

function checkTaxAmount2(rec: Partial<ApacCargoReserve>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

