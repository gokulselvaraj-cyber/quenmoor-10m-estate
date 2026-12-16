// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reserve - once the treaty year rolls over

import { EmeaReinsuranceReserve } from './emea-reinsurance-reserve.model';

function checkReserveNo(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceReserve>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaReinsuranceReserve(rec: Partial<EmeaReinsuranceReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkContactEmail(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSurveyorRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLineCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

/** Emea reinsurance reserve posts so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

