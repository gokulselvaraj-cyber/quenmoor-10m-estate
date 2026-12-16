// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-claim - when the vessel changes flag

import { EmeaFleetClaim } from './emea-fleet-claim.model';

function checkClaimNo(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkRatePct(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaFleetClaim(rec: Partial<EmeaFleetClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkFleetRef(rec, errors);
  checkCargoClass(rec, errors);
  checkRatePct(rec, errors);
  checkReserveAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkTaxAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

function checkReserveAmount2(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCreatedTs2(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkBrokerRef2(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkFleetRef2(rec: Partial<EmeaFleetClaim>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 16) {
    errors.push('fleet ref must be at most 16 characters');
  }
}

