// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-port - ahead of the audit cut-off

import { EmeaCargoPort } from './emea-cargo-port.model';

function checkPortNo(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCargoClass(rec: Partial<EmeaCargoPort>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateEmeaCargoPort(rec: Partial<EmeaCargoPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkCargoRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkInsuredName(rec, errors);
  checkPerilCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

