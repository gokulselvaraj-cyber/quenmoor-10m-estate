// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-audit - so finance can reconcile

import { CargoAudit } from './cargo-audit.model';

function checkAuditNo(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<CargoAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSettlementDate(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkInsuredName(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkApprovedFlag(rec: Partial<CargoAudit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVesselName(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkEffectiveDate(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateCargoAudit(rec: Partial<CargoAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkCargoRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVesselName(rec, errors);
  checkEffectiveDate(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

function checkLienFlag2(rec: Partial<CargoAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate2(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCargoRef2(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkCountryCode2(rec: Partial<CargoAudit>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

