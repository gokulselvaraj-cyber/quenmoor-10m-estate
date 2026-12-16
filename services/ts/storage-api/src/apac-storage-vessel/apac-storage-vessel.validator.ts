// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-vessel - for the quarter-end accrual

import { ApacStorageVessel } from './apac-storage-vessel.model';

function checkVesselNo(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPerilCode(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLineCount(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<ApacStorageVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateApacStorageVessel(rec: Partial<ApacStorageVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkStorageRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPerilCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLineCount(rec, errors);
  checkNetAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

