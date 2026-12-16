// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-port - when the surveyor report arrives

import { BrokerPort } from './broker-port.model';

function checkPortNo(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<BrokerPort>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCargoClass(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkQuantity(rec: Partial<BrokerPort>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

export function validateBrokerPort(rec: Partial<BrokerPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkCurrencyCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

