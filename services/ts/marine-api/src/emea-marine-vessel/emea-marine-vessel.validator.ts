// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-vessel - before it reaches the ledger

import { EmeaMarineVessel } from './emea-marine-vessel.model';

function checkVesselNo(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkExpiryDate(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaMarineVessel(rec: Partial<EmeaMarineVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkMarineRef(rec, errors);
  checkContainerCount(rec, errors);
  checkSumInsured(rec, errors);
  checkReserveAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkLienFlag2(rec: Partial<EmeaMarineVessel>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

