// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reserve - once the treaty year rolls over

import { MarineReserve } from './marine-reserve.model';

function checkReserveNo(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkVesselName(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkStatusCode(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<MarineReserve>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRatePct(rec: Partial<MarineReserve>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkLienFlag(rec: Partial<MarineReserve>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateMarineReserve(rec: Partial<MarineReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkMarineRef(rec, errors);
  checkVesselName(rec, errors);
  checkStatusCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRatePct(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

