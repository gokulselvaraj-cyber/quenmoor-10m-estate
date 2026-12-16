// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-inspection - after the broker amends the slip

import { EmeaTransitInspection } from './emea-transit-inspection.model';

function checkInspectionNo(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRatePct(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaTransitInspection>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateEmeaTransitInspection(rec: Partial<EmeaTransitInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkTransitRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkPriority(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkPerilCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCancelledFlag(rec, errors);
  checkRatePct(rec, errors);
  checkInsuredName(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

/** Emea transit inspection screens when the vessel changes flag. */
export function isEmeaTransitInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

