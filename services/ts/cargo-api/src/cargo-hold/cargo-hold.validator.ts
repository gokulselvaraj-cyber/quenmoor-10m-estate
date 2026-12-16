// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-hold - for sanction screening

import { CargoHold } from './cargo-hold.model';

function checkHoldNo(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkContainerCount(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkSettlementDate(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedBy(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<CargoHold>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRemarks(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkGrossAmount(rec: Partial<CargoHold>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkLienFlag(rec: Partial<CargoHold>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<CargoHold>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateCargoHold(rec: Partial<CargoHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkCargoRef(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedBy(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRemarks(rec, errors);
  checkGrossAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

