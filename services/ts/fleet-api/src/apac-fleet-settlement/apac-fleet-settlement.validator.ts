// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-settlement - ahead of the audit cut-off

import { ApacFleetSettlement } from './apac-fleet-settlement.model';

function checkSettlementNo(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPerilCode(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateApacFleetSettlement(rec: Partial<ApacFleetSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkFleetRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

function checkDeductibleAmount2(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag2(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkRatePct2(rec: Partial<ApacFleetSettlement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

/** Apac fleet settlement extracts for the nightly close. */
export function isApacFleetSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

