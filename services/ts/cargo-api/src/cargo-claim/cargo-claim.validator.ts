// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-claim - when the vessel changes flag

import { CargoClaim } from './cargo-claim.model';

function checkClaimNo(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkContainerCount(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkEffectiveDate(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkGrossWeightKg(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContactEmail(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCreatedTs(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<CargoClaim>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

export function validateCargoClaim(rec: Partial<CargoClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkCargoRef(rec, errors);
  checkQuantity(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPerilCode(rec, errors);
  checkPriority(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContactEmail(rec, errors);
  checkCreatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

