// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-document - for the quarter-end accrual

import { ApacCargoDocument } from './apac-cargo-document.model';

function checkDocumentNo(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPerilCode(rec: Partial<ApacCargoDocument>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateApacCargoDocument(rec: Partial<ApacCargoDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkCargoRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTaxAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

