// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-settlement - for the nightly close

import { ApacCargoSettlement } from './apac-cargo-settlement.model';

function checkSettlementNo(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkRatePct(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacCargoSettlement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateApacCargoSettlement(rec: Partial<ApacCargoSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkCargoRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLineCount(rec, errors);
  checkSumInsured(rec, errors);
  checkRatePct(rec, errors);
  checkTreatyRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

