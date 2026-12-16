// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-ledger - for the claims handler queue

import { ApacOffshoreLedger } from './apac-offshore-ledger.model';

function checkLedgerNo(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLienFlag(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkRemarks(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacOffshoreLedger>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateApacOffshoreLedger(rec: Partial<ApacOffshoreLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSumInsured(rec, errors);
  checkInsuredName(rec, errors);
  checkSettlementDate(rec, errors);
  checkCargoClass(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfLoading(rec, errors);
  checkRemarks(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

