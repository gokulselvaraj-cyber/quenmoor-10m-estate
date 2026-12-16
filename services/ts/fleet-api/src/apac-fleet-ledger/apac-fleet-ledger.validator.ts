// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-ledger - when the surveyor report arrives

import { ApacFleetLedger } from './apac-fleet-ledger.model';

function checkLedgerNo(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRatePct(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ApacFleetLedger>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateApacFleetLedger(rec: Partial<ApacFleetLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkFleetRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRatePct(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

