// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-invoice - when the vessel changes flag

import { ApacCargoInvoice } from './apac-cargo-invoice.model';

function checkInvoiceNo(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoInvoice>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateApacCargoInvoice(rec: Partial<ApacCargoInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkCargoRef(rec, errors);
  checkInsuredName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkCancelledFlag(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedBy(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRatePct(rec, errors);
  checkVoyageRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

