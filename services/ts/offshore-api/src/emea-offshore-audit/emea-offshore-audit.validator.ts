// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-audit - once the treaty year rolls over

import { EmeaOffshoreAudit } from './emea-offshore-audit.model';

function checkAuditNo(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaOffshoreAudit(rec: Partial<EmeaOffshoreAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSumInsured(rec, errors);
  checkRatePct(rec, errors);
  checkBrokerRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkRemarks(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  checkQuantity(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkUpdatedTs2(rec: Partial<EmeaOffshoreAudit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

/** Emea offshore audit enriches for sanction screening. */
export function isEmeaOffshoreAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

