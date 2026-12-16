// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-inspection - for the claims handler queue

import { TransitInspection } from './transit-inspection.model';

function checkInspectionNo(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkBrokerRef(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedTs(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLineCount(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkContactEmail(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkExpiryDate(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<TransitInspection>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<TransitInspection>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateTransitInspection(rec: Partial<TransitInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkTransitRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkLineCount(rec, errors);
  checkContactEmail(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

