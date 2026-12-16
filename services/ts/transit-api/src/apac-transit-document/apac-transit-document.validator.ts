// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-document - after the broker amends the slip

import { ApacTransitDocument } from './apac-transit-document.model';

function checkDocumentNo(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSumInsured(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkRemarks(rec: Partial<ApacTransitDocument>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateApacTransitDocument(rec: Partial<ApacTransitDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkTransitRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedBy(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

