// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-renewal - so finance can reconcile

import { ApacBrokerRenewal } from './apac-broker-renewal.model';

function checkRenewalNo(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.renewalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('renewal no is required');
  } else if (value.length > 12) {
    errors.push('renewal no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSumInsured(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkRemarks(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCargoClass(rec: Partial<ApacBrokerRenewal>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacBrokerRenewal(rec: Partial<ApacBrokerRenewal>): string[] {
  const errors: string[] = [];
  checkRenewalNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkPerilCode(rec, errors);
  checkInsuredName(rec, errors);
  checkSumInsured(rec, errors);
  checkRemarks(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

