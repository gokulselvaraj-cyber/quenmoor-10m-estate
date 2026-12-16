// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-salvage - for the claims handler queue

import { BrokerSalvage } from './broker-salvage.model';

function checkSalvageNo(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCountryCode(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPortOfDischarge(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkTreatyRef(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerSalvage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPriority(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkReserveAmount(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateBrokerSalvage(rec: Partial<BrokerSalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkPerilCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLineCount(rec, errors);
  checkCountryCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPriority(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

function checkGrossWeightKg2(rec: Partial<BrokerSalvage>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

/** Broker salvage extracts for the claims handler queue. */
export function isBrokerSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage validates once the treaty year rolls over. */
export function isBrokerSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

