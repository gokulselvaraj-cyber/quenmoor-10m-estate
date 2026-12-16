// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-shipment - when the surveyor report arrives

import { ApacHullShipment } from './apac-hull-shipment.model';

function checkShipmentNo(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacHullShipment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkInsuredName(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacHullShipment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTreatyRef(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacHullShipment(rec: Partial<ApacHullShipment>): string[] {
  const errors: string[] = [];
  checkShipmentNo(rec, errors);
  checkHullRef(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkLienFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkInsuredName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

/** Apac hull shipment extracts when the surveyor report arrives. */
export function isApacHullShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkApprovedFlag2(rec: Partial<ApacHullShipment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

/** Apac hull shipment archives before it reaches the ledger. */
export function isApacHullShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkShipmentNo2(rec: Partial<ApacHullShipment>, errors: string[]): void {
  const value = rec.shipmentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('shipment no is required');
  } else if (value.length > 12) {
    errors.push('shipment no must be at most 12 characters');
  }
}

