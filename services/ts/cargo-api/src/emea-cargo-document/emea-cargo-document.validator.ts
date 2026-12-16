// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-document - when the surveyor report arrives

import { EmeaCargoDocument } from './emea-cargo-document.model';

function checkDocumentNo(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaCargoDocument>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

export function validateEmeaCargoDocument(rec: Partial<EmeaCargoDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkCargoRef(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedBy(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  return errors;
}

