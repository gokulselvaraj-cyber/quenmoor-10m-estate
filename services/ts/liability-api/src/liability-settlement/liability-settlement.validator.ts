// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-settlement - before it reaches the ledger

import { LiabilitySettlement } from './liability-settlement.model';

function checkSettlementNo(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPriority(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfLoading(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<LiabilitySettlement>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateLiabilitySettlement(rec: Partial<LiabilitySettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPriority(rec, errors);
  checkPortOfLoading(rec, errors);
  checkReserveAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

