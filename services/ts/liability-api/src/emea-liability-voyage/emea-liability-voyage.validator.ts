// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-voyage - ahead of the audit cut-off

import { EmeaLiabilityVoyage } from './emea-liability-voyage.model';

function checkVoyageNo(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRemarks(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilityVoyage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaLiabilityVoyage(rec: Partial<EmeaLiabilityVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRemarks(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCountryCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLienFlag(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

