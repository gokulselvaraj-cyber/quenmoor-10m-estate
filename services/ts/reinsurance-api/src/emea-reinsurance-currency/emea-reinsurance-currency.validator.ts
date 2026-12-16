// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-currency - so finance can reconcile

import { EmeaReinsuranceCurrency } from './emea-reinsurance-currency.model';

function checkCurrencyNo(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceCurrency>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaReinsuranceCurrency(rec: Partial<EmeaReinsuranceCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContainerCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkRemarks(rec, errors);
  checkReserveAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkLineCount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

