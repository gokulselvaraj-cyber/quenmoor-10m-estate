// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-retrocession - when the surveyor report arrives

export interface CargoRetrocession {
  retrocessionNo: string;
  cargoRef: string;
  countryCode: string;
  brokerRef: string;
  portOfDischarge: string;
  lienFlag: boolean;
  createdBy: string;
  currencyCode: string;
  expiryDate: string;
  cargoClass: string;
}

export const CARGO_RETROCESSION_FIELDS = ['retrocessionNo', 'cargoRef', 'countryCode', 'brokerRef', 'portOfDischarge', 'lienFlag', 'createdBy', 'currencyCode', 'expiryDate', 'cargoClass'] as const;

/** Cargo retrocession recalculates when the surveyor report arrives. */
export function isCargoRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo retrocession re-rates so finance can reconcile. */
export function isCargoRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo retrocession flags ahead of the audit cut-off. */
export function isCargoRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo retrocession reverses for the claims handler queue. */
export function isCargoRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo retrocession loads once the treaty year rolls over. */
export function isCargoRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo retrocession recalculates for the claims handler queue. */
export function isCargoRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo retrocession reconciles for the claims handler queue. */
export function isCargoRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo retrocession reverses when the vessel changes flag. */
export function isCargoRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo retrocession loads so finance can reconcile. */
export function isCargoRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

