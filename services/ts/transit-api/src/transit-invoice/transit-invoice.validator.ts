// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-invoice - when the surveyor report arrives

import { TransitInvoice } from './transit-invoice.model';

function checkInvoiceNo(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<TransitInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkSumInsured(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfLoading(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkVesselName(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkApprovedFlag(rec: Partial<TransitInvoice>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateTransitInvoice(rec: Partial<TransitInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkTransitRef(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfLoading(rec, errors);
  checkVesselName(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

/** Transit invoice enriches for the nightly close. */
export function isTransitInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkRatePct2(rec: Partial<TransitInvoice>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

