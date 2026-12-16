// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-vessel - for the nightly close

import { EmeaLiabilityVessel } from './emea-liability-vessel.model';

function checkVesselNo(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTreatyRef(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityVessel>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateEmeaLiabilityVessel(rec: Partial<EmeaLiabilityVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkLienFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkQuantity(rec, errors);
  checkReserveAmount(rec, errors);
  checkVesselName(rec, errors);
  checkRatePct(rec, errors);
  checkContainerCount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkNetAmount(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

