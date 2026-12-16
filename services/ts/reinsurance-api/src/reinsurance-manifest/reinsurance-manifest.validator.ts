// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-manifest - when the surveyor report arrives

import { ReinsuranceManifest } from './reinsurance-manifest.model';

function checkManifestNo(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPriority(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkSumInsured(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkVesselName(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCancelledFlag(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateReinsuranceManifest(rec: Partial<ReinsuranceManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkContactEmail(rec, errors);
  checkPriority(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkVesselName(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

function checkVesselName2(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkReinsuranceRef2(rec: Partial<ReinsuranceManifest>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

