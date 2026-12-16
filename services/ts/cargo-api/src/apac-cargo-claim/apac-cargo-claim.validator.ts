// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-claim - after the broker amends the slip

import { ApacCargoClaim } from './apac-cargo-claim.model';

function checkClaimNo(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkStatusCode(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkQuantity(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacCargoClaim>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacCargoClaim(rec: Partial<ApacCargoClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkCargoRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLienFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkRemarks(rec, errors);
  checkQuantity(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

