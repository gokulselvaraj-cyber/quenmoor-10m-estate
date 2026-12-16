// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-inspection - before it reaches the ledger

import { EmeaHullInspection } from './emea-hull-inspection.model';

function checkInspectionNo(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaHullInspection>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaHullInspection(rec: Partial<EmeaHullInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkHullRef(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

