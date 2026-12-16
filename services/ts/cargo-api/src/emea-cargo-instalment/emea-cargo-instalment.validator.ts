// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-instalment - when the surveyor report arrives

import { EmeaCargoInstalment } from './emea-cargo-instalment.model';

function checkInstalmentNo(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.instalmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('instalment no is required');
  } else if (value.length > 12) {
    errors.push('instalment no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaCargoInstalment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaCargoInstalment(rec: Partial<EmeaCargoInstalment>): string[] {
  const errors: string[] = [];
  checkInstalmentNo(rec, errors);
  checkCargoRef(rec, errors);
  checkLienFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkNetAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkVoyageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  checkContainerCount(rec, errors);
  checkPriority(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

