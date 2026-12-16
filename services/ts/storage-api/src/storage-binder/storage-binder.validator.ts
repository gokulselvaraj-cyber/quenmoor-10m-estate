// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-binder - for the nightly close

import { StorageBinder } from './storage-binder.model';

function checkBinderNo(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<StorageBinder>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPerilCode(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<StorageBinder>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContactEmail(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCargoClass(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLineCount(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedTs(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkVesselName(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCurrencyCode(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRemarks(rec: Partial<StorageBinder>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateStorageBinder(rec: Partial<StorageBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkLienFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkVesselName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

