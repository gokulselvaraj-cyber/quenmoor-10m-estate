// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-manifest - so finance can reconcile

import { EmeaTransitManifest } from './emea-transit-manifest.model';

function checkManifestNo(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaTransitManifest>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateEmeaTransitManifest(rec: Partial<EmeaTransitManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkTransitRef(rec, errors);
  checkContactEmail(rec, errors);
  checkStatusCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

