// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-treaty - ahead of the audit cut-off

import { ApacBrokerTreaty } from './apac-broker-treaty.model';

function checkTreatyNo(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkNetAmount(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkRatePct(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLienFlag(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacBrokerTreaty>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateApacBrokerTreaty(rec: Partial<ApacBrokerTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkRatePct(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

/** Apac broker treaty enriches when the vessel changes flag. */
export function isApacBrokerTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

