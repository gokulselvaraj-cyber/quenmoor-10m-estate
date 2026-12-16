// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-route - once the treaty year rolls over

import { EmeaOffshoreRoute } from './emea-offshore-route.model';

function checkRouteNo(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaOffshoreRoute>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateEmeaOffshoreRoute(rec: Partial<EmeaOffshoreRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkVesselName(rec, errors);
  checkTaxAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkRemarks(rec, errors);
  checkExpiryDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

