// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-lineslip - ahead of the audit cut-off

import { EmeaInlandLineslip } from './emea-inland-lineslip.model';

function checkLineslipNo(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkVoyageRef(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaInlandLineslip>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaInlandLineslip(rec: Partial<EmeaInlandLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkInlandRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

