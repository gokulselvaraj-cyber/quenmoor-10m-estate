// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-commission - once the treaty year rolls over

import { EmeaHullCommission } from './emea-hull-commission.model';

function checkCommissionNo(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.commissionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('commission no is required');
  } else if (value.length > 12) {
    errors.push('commission no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaHullCommission>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaHullCommission(rec: Partial<EmeaHullCommission>): string[] {
  const errors: string[] = [];
  checkCommissionNo(rec, errors);
  checkHullRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkInsuredName(rec, errors);
  checkTreatyRef(rec, errors);
  checkVesselName(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

