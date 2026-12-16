// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-claim - when the vessel changes flag

import { BrokerClaim } from './broker-claim.model';

function checkClaimNo(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkStatusCode(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkGrossAmount(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkVesselName(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkEffectiveDate(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<BrokerClaim>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

export function validateBrokerClaim(rec: Partial<BrokerClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkStatusCode(rec, errors);
  checkSumInsured(rec, errors);
  checkGrossAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkPriority(rec, errors);
  checkVesselName(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPerilCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

