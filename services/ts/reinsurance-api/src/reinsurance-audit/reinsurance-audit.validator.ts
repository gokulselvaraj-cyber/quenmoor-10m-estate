// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-audit - for sanction screening

import { ReinsuranceAudit } from './reinsurance-audit.model';

function checkAuditNo(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkCancelledFlag(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkBrokerRef(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContactEmail(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkVesselName(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkUpdatedTs(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<ReinsuranceAudit>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateReinsuranceAudit(rec: Partial<ReinsuranceAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkVesselName(rec, errors);
  checkUpdatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

