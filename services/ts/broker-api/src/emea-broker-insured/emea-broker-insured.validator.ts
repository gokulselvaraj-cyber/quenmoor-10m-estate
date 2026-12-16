// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-insured - for the quarter-end accrual

import { EmeaBrokerInsured } from './emea-broker-insured.model';

function checkInsuredNo(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVesselName(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaBrokerInsured>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaBrokerInsured(rec: Partial<EmeaBrokerInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVesselName(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

