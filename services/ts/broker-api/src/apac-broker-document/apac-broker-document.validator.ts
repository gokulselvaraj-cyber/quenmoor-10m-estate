// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-document - for the claims handler queue

import { ApacBrokerDocument } from './apac-broker-document.model';

function checkDocumentNo(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<ApacBrokerDocument>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

export function validateApacBrokerDocument(rec: Partial<ApacBrokerDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

