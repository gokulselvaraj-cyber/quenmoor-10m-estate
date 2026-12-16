// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-invoice - for sanction screening

import { EmeaBrokerInvoice } from './emea-broker-invoice.model';

function checkInvoiceNo(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaBrokerInvoice>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateEmeaBrokerInvoice(rec: Partial<EmeaBrokerInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCargoClass(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkNetAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkVesselName(rec, errors);
  checkExpiryDate(rec, errors);
  checkSumInsured(rec, errors);
  checkStatusCode(rec, errors);
  checkPriority(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

