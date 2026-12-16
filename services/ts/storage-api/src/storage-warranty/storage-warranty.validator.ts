// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-warranty - so finance can reconcile

import { StorageWarranty } from './storage-warranty.model';

function checkWarrantyNo(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.warrantyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('warranty no is required');
  } else if (value.length > 12) {
    errors.push('warranty no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkEffectiveDate(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedTs(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<StorageWarranty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<StorageWarranty>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateStorageWarranty(rec: Partial<StorageWarranty>): string[] {
  const errors: string[] = [];
  checkWarrantyNo(rec, errors);
  checkStorageRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSurveyorRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkReserveAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

