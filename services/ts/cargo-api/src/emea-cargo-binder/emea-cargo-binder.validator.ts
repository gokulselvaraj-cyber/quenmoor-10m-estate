// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-binder - for the monthly bordereau

import { EmeaCargoBinder } from './emea-cargo-binder.model';

function checkBinderNo(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVesselName(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaCargoBinder>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaCargoBinder(rec: Partial<EmeaCargoBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkCargoRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCargoClass(rec, errors);
  checkQuantity(rec, errors);
  checkInsuredName(rec, errors);
  checkPerilCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  checkLineCount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVesselName(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

