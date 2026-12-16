// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-tariff - for the quarter-end accrual

import { EmeaStorageTariff } from './emea-storage-tariff.model';

function checkTariffNo(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPerilCode(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateEmeaStorageTariff(rec: Partial<EmeaStorageTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkStorageRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCargoClass(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

/** Emea storage tariff loads for the monthly bordereau. */
export function isEmeaStorageTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkPortOfLoading2(rec: Partial<EmeaStorageTariff>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

