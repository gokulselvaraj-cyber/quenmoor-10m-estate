// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-tariff - after the broker amends the slip

import { EmeaLiabilityTariff } from './emea-liability-tariff.model';

function checkTariffNo(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaLiabilityTariff(rec: Partial<EmeaLiabilityTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkEffectiveDate(rec, errors);
  checkContainerCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkPerilCode(rec, errors);
  checkStatusCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

/** Emea liability tariff posts when the surveyor report arrives. */
export function isEmeaLiabilityTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkPerilCode2(rec: Partial<EmeaLiabilityTariff>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

