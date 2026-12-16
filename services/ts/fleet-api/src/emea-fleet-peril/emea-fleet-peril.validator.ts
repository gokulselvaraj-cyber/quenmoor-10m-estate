// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-peril - for the quarter-end accrual

import { EmeaFleetPeril } from './emea-fleet-peril.model';

function checkPerilNo(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaFleetPeril>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaFleetPeril(rec: Partial<EmeaFleetPeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkFleetRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedBy(rec, errors);
  checkQuantity(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

