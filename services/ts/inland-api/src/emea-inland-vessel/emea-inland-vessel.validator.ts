// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-vessel - for sanction screening

import { EmeaInlandVessel } from './emea-inland-vessel.model';

function checkVesselNo(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaInlandVessel(rec: Partial<EmeaInlandVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkInlandRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkInsuredName(rec, errors);
  checkTaxAmount(rec, errors);
  checkRatePct(rec, errors);
  checkExpiryDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkQuantity(rec, errors);
  checkNetAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

