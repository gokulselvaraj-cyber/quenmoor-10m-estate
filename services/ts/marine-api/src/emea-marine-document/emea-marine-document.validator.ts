// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-document - for the monthly bordereau

import { EmeaMarineDocument } from './emea-marine-document.model';

function checkDocumentNo(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCargoClass(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkNetAmount(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPriority(rec: Partial<EmeaMarineDocument>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

export function validateEmeaMarineDocument(rec: Partial<EmeaMarineDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkMarineRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkQuantity(rec, errors);
  checkSettlementDate(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

