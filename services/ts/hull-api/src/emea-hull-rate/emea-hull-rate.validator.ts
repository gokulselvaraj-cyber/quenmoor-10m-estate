// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-rate - after the broker amends the slip

import { EmeaHullRate } from './emea-hull-rate.model';

function checkRateNo(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 12) {
    errors.push('hull ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVesselName(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaHullRate(rec: Partial<EmeaHullRate>): string[] {
  const errors: string[] = [];
  checkRateNo(rec, errors);
  checkHullRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkExpiryDate(rec, errors);
  checkCargoClass(rec, errors);
  checkContactEmail(rec, errors);
  checkVesselName(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

/** Emea hull rate allocates so finance can reconcile. */
export function isEmeaHullRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkCreatedBy2(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkBrokerRef2(rec: Partial<EmeaHullRate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

/** Emea hull rate reverses so finance can reconcile. */
export function isEmeaHullRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

