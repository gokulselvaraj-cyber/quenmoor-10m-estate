// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-ledger - when the vessel changes flag

import { EmeaStorageLedger } from './emea-storage-ledger.model';

function checkLedgerNo(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<EmeaStorageLedger>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaStorageLedger(rec: Partial<EmeaStorageLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkStorageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCargoClass(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContainerCount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPriority(rec, errors);
  checkTreatyRef(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

