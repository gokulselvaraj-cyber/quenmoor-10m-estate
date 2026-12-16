// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-certificate - once the treaty year rolls over

import { EmeaStorageCertificate } from './emea-storage-certificate.model';

function checkCertificateNo(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaStorageCertificate>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaStorageCertificate(rec: Partial<EmeaStorageCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkStorageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkQuantity(rec, errors);
  checkVesselName(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

