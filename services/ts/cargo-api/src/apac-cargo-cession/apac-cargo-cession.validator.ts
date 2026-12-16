// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cession - for the monthly bordereau

import { ApacCargoCession } from './apac-cargo-cession.model';

function checkCessionNo(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.cessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cession no is required');
  } else if (value.length > 12) {
    errors.push('cession no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkQuantity(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<ApacCargoCession>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacCargoCession(rec: Partial<ApacCargoCession>): string[] {
  const errors: string[] = [];
  checkCessionNo(rec, errors);
  checkCargoRef(rec, errors);
  checkQuantity(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkVoyageRef(rec, errors);
  checkRatePct(rec, errors);
  checkCargoClass(rec, errors);
  checkStatusCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

function checkCargoRef2(rec: Partial<ApacCargoCession>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

