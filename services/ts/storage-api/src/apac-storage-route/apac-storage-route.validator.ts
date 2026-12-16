// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-route - ahead of the audit cut-off

import { ApacStorageRoute } from './apac-storage-route.model';

function checkRouteNo(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContainerCount(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkVesselName(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacStorageRoute>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateApacStorageRoute(rec: Partial<ApacStorageRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkVesselName(rec, errors);
  checkCreatedBy(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

