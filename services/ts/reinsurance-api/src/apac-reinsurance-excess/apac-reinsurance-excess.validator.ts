// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-excess - after the broker amends the slip

import { ApacReinsuranceExcess } from './apac-reinsurance-excess.model';

function checkExcessNo(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkNetAmount(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacReinsuranceExcess>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateApacReinsuranceExcess(rec: Partial<ApacReinsuranceExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCountryCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkSumInsured(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkNetAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkTaxAmount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

