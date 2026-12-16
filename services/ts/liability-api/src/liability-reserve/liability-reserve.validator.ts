// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reserve - once the treaty year rolls over

import { LiabilityReserve } from './liability-reserve.model';

function checkReserveNo(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkRemarks(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkGrossAmount(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPerilCode(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<LiabilityReserve>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSettlementDate(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<LiabilityReserve>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateLiabilityReserve(rec: Partial<LiabilityReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkNetAmount(rec, errors);
  checkRemarks(rec, errors);
  checkGrossAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

