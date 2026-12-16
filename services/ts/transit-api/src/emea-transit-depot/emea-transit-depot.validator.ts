// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-depot - once the treaty year rolls over

import { EmeaTransitDepot } from './emea-transit-depot.model';

function checkDepotNo(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.depotNo;
  if (value === undefined || value.trim() === '') {
    errors.push('depot no is required');
  } else if (value.length > 12) {
    errors.push('depot no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkQuantity(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaTransitDepot(rec: Partial<EmeaTransitDepot>): string[] {
  const errors: string[] = [];
  checkDepotNo(rec, errors);
  checkTransitRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkRemarks(rec, errors);
  checkInsuredName(rec, errors);
  checkQuantity(rec, errors);
  checkLienFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

function checkUpdatedTs2(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

/** Emea transit depot screens once the treaty year rolls over. */
export function isEmeaTransitDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkSettlementDate2(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRemarks2(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkQuantity2(rec: Partial<EmeaTransitDepot>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

