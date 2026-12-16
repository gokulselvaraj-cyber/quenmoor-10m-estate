// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-manifest - when the vessel changes flag

import { EmeaLiabilityManifest } from './emea-liability-manifest.model';

function checkManifestNo(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityManifest>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateEmeaLiabilityManifest(rec: Partial<EmeaLiabilityManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkQuantity(rec, errors);
  checkLienFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkReserveAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

