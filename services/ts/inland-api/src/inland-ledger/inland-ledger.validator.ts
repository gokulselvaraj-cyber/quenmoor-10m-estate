// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-ledger - ahead of the audit cut-off

import { InlandLedger } from './inland-ledger.model';

function checkLedgerNo(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkVesselName(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCancelledFlag(rec: Partial<InlandLedger>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVoyageRef(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCargoClass(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPerilCode(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<InlandLedger>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContainerCount(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkQuantity(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkRatePct(rec: Partial<InlandLedger>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

export function validateInlandLedger(rec: Partial<InlandLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCountryCode(rec, errors);
  checkVesselName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkInsuredName(rec, errors);
  checkCargoClass(rec, errors);
  checkPerilCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkQuantity(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

