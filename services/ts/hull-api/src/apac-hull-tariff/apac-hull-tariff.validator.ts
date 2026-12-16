// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-tariff - ahead of the audit cut-off

import { ApacHullTariff } from './apac-hull-tariff.model';

function checkTariffNo(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLineCount(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacHullTariff>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkRemarks(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkStatusCode(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkInsuredName(rec: Partial<ApacHullTariff>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateApacHullTariff(rec: Partial<ApacHullTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkHullRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCreatedTs(rec, errors);
  checkCreatedBy(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLineCount(rec, errors);
  checkSumInsured(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPortOfLoading(rec, errors);
  checkRemarks(rec, errors);
  checkStatusCode(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

