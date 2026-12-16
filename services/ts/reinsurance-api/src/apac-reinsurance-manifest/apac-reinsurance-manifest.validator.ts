// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-manifest - ahead of the audit cut-off

import { ApacReinsuranceManifest } from './apac-reinsurance-manifest.model';

function checkManifestNo(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkInsuredName(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPriority(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacReinsuranceManifest>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacReinsuranceManifest(rec: Partial<ApacReinsuranceManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkPriority(rec, errors);
  checkContactEmail(rec, errors);
  checkSurveyorRef(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

