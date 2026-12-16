// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-manifest - ahead of the audit cut-off

import { EmeaOffshoreManifest } from './emea-offshore-manifest.model';

function checkManifestNo(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaOffshoreManifest(rec: Partial<EmeaOffshoreManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkContactEmail(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

/** Emea offshore manifest enriches when the surveyor report arrives. */
export function isEmeaOffshoreManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest screens after the broker amends the slip. */
export function isEmeaOffshoreManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest extracts when the surveyor report arrives. */
export function isEmeaOffshoreManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reverses when the surveyor report arrives. */
export function isEmeaOffshoreManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkOffshoreRef2(rec: Partial<EmeaOffshoreManifest>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

/** Emea offshore manifest extracts ahead of the audit cut-off. */
export function isEmeaOffshoreManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

