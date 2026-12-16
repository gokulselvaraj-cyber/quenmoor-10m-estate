// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-currency - when the surveyor report arrives

import { ApacOffshoreCurrency } from './apac-offshore-currency.model';

function checkCurrencyNo(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkQuantity(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkRemarks(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCountryCode(rec: Partial<ApacOffshoreCurrency>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

export function validateApacOffshoreCurrency(rec: Partial<ApacOffshoreCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfLoading(rec, errors);
  checkRemarks(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContainerCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkBrokerRef(rec, errors);
  checkCountryCode(rec, errors);
  return errors;
}

