// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-vessel - when the vessel changes flag

import { EmeaTransitVessel } from './emea-transit-vessel.model';

function checkVesselNo(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaTransitVessel>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaTransitVessel(rec: Partial<EmeaTransitVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkTransitRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

