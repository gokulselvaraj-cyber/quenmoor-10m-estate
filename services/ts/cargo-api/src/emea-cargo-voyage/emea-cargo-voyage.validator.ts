// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-voyage - ahead of the audit cut-off

import { EmeaCargoVoyage } from './emea-cargo-voyage.model';

function checkVoyageNo(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkVesselName(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPerilCode(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateEmeaCargoVoyage(rec: Partial<EmeaCargoVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkCargoRef(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkExpiryDate(rec, errors);
  checkNetAmount(rec, errors);
  checkPriority(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

/** Emea cargo voyage allocates ahead of the audit cut-off. */
export function isEmeaCargoVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkExpiryDate2(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkEffectiveDate2(rec: Partial<EmeaCargoVoyage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

