// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-tariff - when the vessel changes flag

import { ApacStorageTariff } from './apac-storage-tariff.model';

function checkTariffNo(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkCountryCode(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkVoyageRef(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkStatusCode(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<ApacStorageTariff>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateApacStorageTariff(rec: Partial<ApacStorageTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkVoyageRef(rec, errors);
  checkStatusCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

