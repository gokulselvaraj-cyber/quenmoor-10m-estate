// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-tariff - before it reaches the ledger

import { LiabilityTariff } from './liability-tariff.model';

function checkTariffNo(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<LiabilityTariff>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkVesselName(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCurrencyCode(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<LiabilityTariff>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateLiabilityTariff(rec: Partial<LiabilityTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkVesselName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

