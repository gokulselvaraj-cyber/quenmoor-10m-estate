// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-allocation - once the treaty year rolls over

import { EmeaMarineAllocation } from './emea-marine-allocation.model';

function checkAllocationNo(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.allocationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('allocation no is required');
  } else if (value.length > 12) {
    errors.push('allocation no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkNetAmount(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaMarineAllocation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaMarineAllocation(rec: Partial<EmeaMarineAllocation>): string[] {
  const errors: string[] = [];
  checkAllocationNo(rec, errors);
  checkMarineRef(rec, errors);
  checkSumInsured(rec, errors);
  checkVesselName(rec, errors);
  checkBrokerRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkApprovedFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

