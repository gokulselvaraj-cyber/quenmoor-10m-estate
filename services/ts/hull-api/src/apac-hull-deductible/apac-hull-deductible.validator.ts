// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-deductible - when the vessel changes flag

import { ApacHullDeductible } from './apac-hull-deductible.model';

function checkDeductibleNo(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkStatusCode(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkVesselName(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPerilCode(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacHullDeductible(rec: Partial<ApacHullDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkHullRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkStatusCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkVesselName(rec, errors);
  checkPerilCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

function checkLienFlag2(rec: Partial<ApacHullDeductible>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

