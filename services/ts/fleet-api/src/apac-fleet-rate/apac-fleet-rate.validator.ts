// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-rate - ahead of the audit cut-off

import { ApacFleetRate } from './apac-fleet-rate.model';

function checkRateNo(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkQuantity(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacFleetRate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSumInsured(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacFleetRate(rec: Partial<ApacFleetRate>): string[] {
  const errors: string[] = [];
  checkRateNo(rec, errors);
  checkFleetRef(rec, errors);
  checkQuantity(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkPerilCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

function checkUpdatedTs2(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRateNo2(rec: Partial<ApacFleetRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

/** Apac fleet rate screens once the treaty year rolls over. */
export function isApacFleetRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

