// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-ledger - before it reaches the ledger

import { EmeaFleetLedger } from './emea-fleet-ledger.model';

function checkLedgerNo(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCargoClass(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaFleetLedger>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateEmeaFleetLedger(rec: Partial<EmeaFleetLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkFleetRef(rec, errors);
  checkSumInsured(rec, errors);
  checkVesselName(rec, errors);
  checkGrossAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkContactEmail(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContainerCount(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

