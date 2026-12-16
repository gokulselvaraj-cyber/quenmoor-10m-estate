// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reserve - before it reaches the ledger

import { InlandReserve } from './inland-reserve.model';

function checkReserveNo(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.reserveNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reserve no is required');
  } else if (value.length > 12) {
    errors.push('reserve no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkQuantity(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<InlandReserve>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPriority(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkVesselName(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkExpiryDate(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPerilCode(rec: Partial<InlandReserve>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateInlandReserve(rec: Partial<InlandReserve>): string[] {
  const errors: string[] = [];
  checkReserveNo(rec, errors);
  checkInlandRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPriority(rec, errors);
  checkVesselName(rec, errors);
  checkExpiryDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTreatyRef(rec, errors);
  checkStatusCode(rec, errors);
  checkSumInsured(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

