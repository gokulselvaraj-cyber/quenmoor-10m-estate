// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-manifest - so finance can reconcile

import { EmeaCargoManifest } from './emea-cargo-manifest.model';

function checkManifestNo(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaCargoManifest(rec: Partial<EmeaCargoManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkCargoRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkCountryCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkLineCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkCountryCode2(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkEffectiveDate2(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag2(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

/** Emea cargo manifest extracts for the claims handler queue. */
export function isEmeaCargoManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkCancelledFlag2(rec: Partial<EmeaCargoManifest>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

