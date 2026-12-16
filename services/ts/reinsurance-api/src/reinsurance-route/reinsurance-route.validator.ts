// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-route - so finance can reconcile

import { ReinsuranceRoute } from './reinsurance-route.model';

function checkRouteNo(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRemarks(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkVesselName(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkSettlementDate(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ReinsuranceRoute>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateReinsuranceRoute(rec: Partial<ReinsuranceRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkTaxAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRemarks(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

/** Reinsurance route allocates after the broker amends the slip. */
export function isReinsuranceRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route archives for the monthly bordereau. */
export function isReinsuranceRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

