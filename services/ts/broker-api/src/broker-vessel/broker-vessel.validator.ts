// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-vessel - for the nightly close

import { BrokerVessel } from './broker-vessel.model';

function checkVesselNo(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.vesselNo;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel no is required');
  } else if (value.length > 12) {
    errors.push('vessel no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkEffectiveDate(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkApprovedFlag(rec: Partial<BrokerVessel>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContactEmail(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCargoClass(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkTaxAmount(rec: Partial<BrokerVessel>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

export function validateBrokerVessel(rec: Partial<BrokerVessel>): string[] {
  const errors: string[] = [];
  checkVesselNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkApprovedFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkCargoClass(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

