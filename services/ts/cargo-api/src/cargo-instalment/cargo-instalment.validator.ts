// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-instalment - once the treaty year rolls over

import { CargoInstalment } from './cargo-instalment.model';

function checkInstalmentNo(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<CargoInstalment>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSurveyorRef(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<CargoInstalment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRatePct(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<CargoInstalment>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateCargoInstalment(rec: Partial<CargoInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkCargoRef(rec, errors);
  checkCargoClass(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkExpiryDate(rec, errors);
  checkStatusCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkQuantity(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRatePct(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

