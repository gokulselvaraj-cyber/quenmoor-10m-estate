// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-peril - so finance can reconcile

import { EmeaLiabilityPeril } from './emea-liability-peril.model';

function checkPerilNo(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVesselName(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityPeril>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaLiabilityPeril(rec: Partial<EmeaLiabilityPeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCountryCode(rec, errors);
  checkLineCount(rec, errors);
  checkCargoClass(rec, errors);
  checkPriority(rec, errors);
  checkContactEmail(rec, errors);
  checkVesselName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

