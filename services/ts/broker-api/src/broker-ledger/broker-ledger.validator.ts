// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-ledger - for the monthly bordereau

import { BrokerLedger } from './broker-ledger.model';

function checkLedgerNo(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkNetAmount(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkQuantity(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkExpiryDate(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLienFlag(rec: Partial<BrokerLedger>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPriority(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkTreatyRef(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<BrokerLedger>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedTs(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<BrokerLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateBrokerLedger(rec: Partial<BrokerLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkQuantity(rec, errors);
  checkExpiryDate(rec, errors);
  checkVesselName(rec, errors);
  checkLienFlag(rec, errors);
  checkPriority(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkTreatyRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

