// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-renewal - ahead of the audit cut-off

import { EmeaBrokerRenewal } from './emea-broker-renewal.model';

function checkRenewalNo(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPerilCode(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaBrokerRenewal(rec: Partial<EmeaBrokerRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkQuantity(rec, errors);
  checkLienFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkCurrencyCode2(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCancelledFlag2(rec: Partial<EmeaBrokerRenewal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

