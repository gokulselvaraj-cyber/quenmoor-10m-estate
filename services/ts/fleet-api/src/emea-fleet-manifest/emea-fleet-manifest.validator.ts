// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-manifest - so finance can reconcile

import { EmeaFleetManifest } from './emea-fleet-manifest.model';

function checkManifestNo(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaFleetManifest>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaFleetManifest(rec: Partial<EmeaFleetManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkFleetRef(rec, errors);
  checkPriority(rec, errors);
  checkInsuredName(rec, errors);
  checkTreatyRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkQuantity(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

