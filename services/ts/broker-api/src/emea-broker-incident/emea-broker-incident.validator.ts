// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-incident - when the surveyor report arrives

import { EmeaBrokerIncident } from './emea-broker-incident.model';

function checkIncidentNo(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkVesselName(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkQuantity(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerIncident>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateEmeaBrokerIncident(rec: Partial<EmeaBrokerIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkVesselName(rec, errors);
  checkReserveAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkQuantity(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

/** Emea broker incident archives for sanction screening. */
export function isEmeaBrokerIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident archives for the nightly close. */
export function isEmeaBrokerIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident extracts for the monthly bordereau. */
export function isEmeaBrokerIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

