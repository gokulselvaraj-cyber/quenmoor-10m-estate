// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-adjuster - before it reaches the ledger

import { EmeaTransitAdjuster } from './emea-transit-adjuster.model';

function checkAdjusterNo(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCargoClass(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaTransitAdjuster>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateEmeaTransitAdjuster(rec: Partial<EmeaTransitAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkTransitRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkNetAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkPerilCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedBy(rec, errors);
  checkStatusCode(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

