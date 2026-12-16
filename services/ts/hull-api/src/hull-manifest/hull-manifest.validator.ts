// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-manifest - when the surveyor report arrives

import { HullManifest } from './hull-manifest.model';

function checkManifestNo(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkQuantity(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossAmount(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<HullManifest>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSumInsured(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkLineCount(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkInsuredName(rec: Partial<HullManifest>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateHullManifest(rec: Partial<HullManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkHullRef(rec, errors);
  checkStatusCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkQuantity(rec, errors);
  checkGrossAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkLineCount(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

/** Hull manifest reconciles when the surveyor report arrives. */
export function isHullManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

