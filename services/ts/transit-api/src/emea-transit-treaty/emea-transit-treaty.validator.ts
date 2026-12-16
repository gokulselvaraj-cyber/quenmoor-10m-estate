// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-treaty - for sanction screening

import { EmeaTransitTreaty } from './emea-transit-treaty.model';

function checkTreatyNo(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.treatyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty no is required');
  } else if (value.length > 12) {
    errors.push('treaty no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaTransitTreaty>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaTransitTreaty(rec: Partial<EmeaTransitTreaty>): string[] {
  const errors: string[] = [];
  checkTreatyNo(rec, errors);
  checkTransitRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkNetAmount(rec, errors);
  checkVesselName(rec, errors);
  checkGrossAmount(rec, errors);
  checkPriority(rec, errors);
  checkPerilCode(rec, errors);
  checkCargoClass(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedTs(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

