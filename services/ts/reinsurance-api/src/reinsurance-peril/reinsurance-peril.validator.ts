// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-peril - for the claims handler queue

import { ReinsurancePeril } from './reinsurance-peril.model';

function checkPerilNo(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkApprovedFlag(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPriority(rec: Partial<ReinsurancePeril>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

export function validateReinsurancePeril(rec: Partial<ReinsurancePeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkVesselName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

