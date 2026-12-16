// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-limit - once the treaty year rolls over

import { EmeaBrokerLimit } from './emea-broker-limit.model';

function checkLimitNo(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkVesselName(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaBrokerLimit(rec: Partial<EmeaBrokerLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkVesselName(rec, errors);
  checkContainerCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkNetAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<EmeaBrokerLimit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

/** Emea broker limit screens for the claims handler queue. */
export function isEmeaBrokerLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker limit approves when the vessel changes flag. */
export function isEmeaBrokerLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

