// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-lineslip - when the surveyor report arrives

import { BrokerLineslip } from './broker-lineslip.model';

function checkLineslipNo(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContainerCount(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkQuantity(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCurrencyCode(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerLineslip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkInsuredName(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPortOfDischarge(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkGrossWeightKg(rec: Partial<BrokerLineslip>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateBrokerLineslip(rec: Partial<BrokerLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkContainerCount(rec, errors);
  checkQuantity(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

