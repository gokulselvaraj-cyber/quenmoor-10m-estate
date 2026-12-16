// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-deductible - before it reaches the ledger

import { ReinsuranceDeductible } from './reinsurance-deductible.model';

function checkDeductibleNo(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkContainerCount(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVesselName(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkRatePct(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkReserveAmount(rec: Partial<ReinsuranceDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateReinsuranceDeductible(rec: Partial<ReinsuranceDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPerilCode(rec, errors);
  checkContainerCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkRatePct(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

