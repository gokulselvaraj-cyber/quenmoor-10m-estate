// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-commission - once the treaty year rolls over

import { EmeaFleetCommission } from './emea-fleet-commission.model';

function checkCommissionNo(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaFleetCommission>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaFleetCommission(rec: Partial<EmeaFleetCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkFleetRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  checkVesselName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

