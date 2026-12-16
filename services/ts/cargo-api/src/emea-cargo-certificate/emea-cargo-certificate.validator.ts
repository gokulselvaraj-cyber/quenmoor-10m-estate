// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-certificate - when the surveyor report arrives

import { EmeaCargoCertificate } from './emea-cargo-certificate.model';

function checkCertificateNo(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaCargoCertificate>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaCargoCertificate(rec: Partial<EmeaCargoCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkCargoRef(rec, errors);
  checkQuantity(rec, errors);
  checkBrokerRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkRemarks(rec, errors);
  checkContactEmail(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

