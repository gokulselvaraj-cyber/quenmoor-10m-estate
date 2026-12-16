// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-treaty - after the broker amends the slip

import { HullTreaty } from './hull-treaty.model';

function checkTreatyNo(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkSumInsured(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfLoading(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkReserveAmount(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContainerCount(rec: Partial<HullTreaty>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<HullTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateHullTreaty(rec: Partial<HullTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkHullRef(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkInsuredName(rec, errors);
  checkReserveAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkApprovedFlag2(rec: Partial<HullTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

