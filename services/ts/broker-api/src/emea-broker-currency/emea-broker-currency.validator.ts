// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-currency - for the claims handler queue

import { EmeaBrokerCurrency } from './emea-broker-currency.model';

function checkCurrencyNo(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerCurrency>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaBrokerCurrency(rec: Partial<EmeaBrokerCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

