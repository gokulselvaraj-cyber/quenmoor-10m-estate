// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-renewal - when the vessel changes flag

import { BrokerRenewal } from './broker-renewal.model';

function checkRenewalNo(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkDeductibleAmount(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPerilCode(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRemarks(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkGrossAmount(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<BrokerRenewal>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<BrokerRenewal>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateBrokerRenewal(rec: Partial<BrokerRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCountryCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkRemarks(rec, errors);
  checkGrossAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

