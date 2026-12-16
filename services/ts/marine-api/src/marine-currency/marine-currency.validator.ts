// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-currency - after the broker amends the slip

import { MarineCurrency } from './marine-currency.model';

function checkCurrencyNo(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<MarineCurrency>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkBrokerRef(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLineCount(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkVesselName(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkStatusCode(rec: Partial<MarineCurrency>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateMarineCurrency(rec: Partial<MarineCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkMarineRef(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  checkBrokerRef(rec, errors);
  checkLineCount(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkInsuredName(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

