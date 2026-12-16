// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-condition - after the broker amends the slip

import { TransitCondition } from './transit-condition.model';

function checkConditionNo(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPriority(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkStatusCode(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCountryCode(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkTaxAmount(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<TransitCondition>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateTransitCondition(rec: Partial<TransitCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkTransitRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkPriority(rec, errors);
  checkStatusCode(rec, errors);
  checkCountryCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

