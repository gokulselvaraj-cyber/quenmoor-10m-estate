// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-warranty - for the claims handler queue

import { EmeaBrokerWarranty } from './emea-broker-warranty.model';

function checkWarrantyNo(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.warrantyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('warranty no is required');
  } else if (value.length > 12) {
    errors.push('warranty no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerWarranty>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaBrokerWarranty(rec: Partial<EmeaBrokerWarranty>): string[] {
  const errors: string[] = [];
  checkWarrantyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkQuantity(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  checkTaxAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkExpiryDate(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkSumInsured(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

