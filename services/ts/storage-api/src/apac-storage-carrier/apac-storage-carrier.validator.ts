// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-carrier - ahead of the audit cut-off

import { ApacStorageCarrier } from './apac-storage-carrier.model';

function checkCarrierNo(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRemarks(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCountryCode(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacStorageCarrier>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

export function validateApacStorageCarrier(rec: Partial<ApacStorageCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkStorageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkRemarks(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkGrossAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkRatePct(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  checkPerilCode(rec, errors);
  checkVesselName(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

