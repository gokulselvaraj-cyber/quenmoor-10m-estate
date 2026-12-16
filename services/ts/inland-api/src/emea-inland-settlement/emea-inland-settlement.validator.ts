// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-settlement - for the quarter-end accrual

import { EmeaInlandSettlement } from './emea-inland-settlement.model';

function checkSettlementNo(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossAmount(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandSettlement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaInlandSettlement(rec: Partial<EmeaInlandSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkInlandRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  checkLineCount(rec, errors);
  checkStatusCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedTs(rec, errors);
  checkVesselName(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

