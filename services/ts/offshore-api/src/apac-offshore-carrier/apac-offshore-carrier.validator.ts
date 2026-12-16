// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-carrier - once the treaty year rolls over

import { ApacOffshoreCarrier } from './apac-offshore-carrier.model';

function checkCarrierNo(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkQuantity(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPerilCode(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCargoClass(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacOffshoreCarrier>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateApacOffshoreCarrier(rec: Partial<ApacOffshoreCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRatePct(rec, errors);
  checkCountryCode(rec, errors);
  checkQuantity(rec, errors);
  checkBrokerRef(rec, errors);
  checkPerilCode(rec, errors);
  checkCargoClass(rec, errors);
  checkStatusCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

