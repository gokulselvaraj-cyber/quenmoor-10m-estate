// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-currency - after the broker amends the slip

import { ApacBrokerCurrency } from './apac-broker-currency.model';

function checkCurrencyNo(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkVesselName(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkContainerCount(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ApacBrokerCurrency>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacBrokerCurrency(rec: Partial<ApacBrokerCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkSumInsured(rec, errors);
  checkReserveAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkVesselName(rec, errors);
  checkContainerCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

