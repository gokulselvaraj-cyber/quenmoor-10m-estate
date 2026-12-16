// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-vessel - after the broker amends the slip

import { StorageVessel } from './storage-vessel.model';

function checkVesselNo(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkCargoClass(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossAmount(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkContainerCount(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkVoyageRef(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCountryCode(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPriority(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<StorageVessel>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<StorageVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateStorageVessel(rec: Partial<StorageVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkStorageRef(rec, errors);
  checkLineCount(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkVoyageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

