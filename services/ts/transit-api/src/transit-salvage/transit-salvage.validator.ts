// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-salvage - for the claims handler queue

import { TransitSalvage } from './transit-salvage.model';

function checkSalvageNo(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkExpiryDate(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkVoyageRef(rec: Partial<TransitSalvage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateTransitSalvage(rec: Partial<TransitSalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkTransitRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkExpiryDate(rec, errors);
  checkContainerCount(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

