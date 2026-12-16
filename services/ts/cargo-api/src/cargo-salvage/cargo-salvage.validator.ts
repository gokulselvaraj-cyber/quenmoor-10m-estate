// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-salvage - for the nightly close

import { CargoSalvage } from './cargo-salvage.model';

function checkSalvageNo(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkReserveAmount(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<CargoSalvage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkRemarks(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkVoyageRef(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<CargoSalvage>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateCargoSalvage(rec: Partial<CargoSalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkCargoRef(rec, errors);
  checkCountryCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkRemarks(rec, errors);
  checkVoyageRef(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

