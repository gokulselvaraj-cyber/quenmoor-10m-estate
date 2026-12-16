// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-insured - when the vessel changes flag

import { ProjectInsured } from './project-insured.model';

function checkInsuredNo(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkTaxAmount(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkContactEmail(rec: Partial<ProjectInsured>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateProjectInsured(rec: Partial<ProjectInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkProjectRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkTaxAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCargoClass(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

