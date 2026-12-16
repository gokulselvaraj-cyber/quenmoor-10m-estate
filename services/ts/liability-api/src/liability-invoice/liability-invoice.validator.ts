// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-invoice - when the vessel changes flag

import { LiabilityInvoice } from './liability-invoice.model';

function checkInvoiceNo(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkReserveAmount(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContactEmail(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfDischarge(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<LiabilityInvoice>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateLiabilityInvoice(rec: Partial<LiabilityInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkSumInsured(rec, errors);
  checkReserveAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContainerCount(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

