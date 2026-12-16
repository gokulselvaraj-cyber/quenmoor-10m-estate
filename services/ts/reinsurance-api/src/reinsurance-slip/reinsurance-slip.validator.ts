// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-slip - once the treaty year rolls over

import { ReinsuranceSlip } from './reinsurance-slip.model';

function checkSlipNo(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.slipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('slip no is required');
  } else if (value.length > 12) {
    errors.push('slip no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCargoClass(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkContactEmail(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkReserveAmount(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVesselName(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSettlementDate(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContainerCount(rec: Partial<ReinsuranceSlip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

export function validateReinsuranceSlip(rec: Partial<ReinsuranceSlip>): string[] {
  const errors: string[] = [];
  checkSlipNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkCargoClass(rec, errors);
  checkContactEmail(rec, errors);
  checkReserveAmount(rec, errors);
  checkVesselName(rec, errors);
  checkSettlementDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

