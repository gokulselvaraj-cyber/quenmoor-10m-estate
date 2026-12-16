// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-container - ahead of the audit cut-off

import { EmeaBrokerContainer } from './emea-broker-container.model';

function checkContainerNo(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerContainer>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaBrokerContainer(rec: Partial<EmeaBrokerContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedBy(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkRemarks(rec, errors);
  checkContactEmail(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

