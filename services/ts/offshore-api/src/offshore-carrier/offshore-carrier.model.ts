// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-carrier - after the broker amends the slip

export interface OffshoreCarrier {
  carrierNo: string;
  offshoreRef: string;
  netAmount: number;
  cargoClass: string;
  settlementDate: string;
  voyageRef: string;
  createdTs?: string;
  perilCode: string;
  grossAmount: number;
  insuredName: string;
  vesselName: string;
}

export const OFFSHORE_CARRIER_FIELDS = ['carrierNo', 'offshoreRef', 'netAmount', 'cargoClass', 'settlementDate', 'voyageRef', 'createdTs', 'perilCode', 'grossAmount', 'insuredName', 'vesselName'] as const;

/** Offshore carrier posts once the treaty year rolls over. */
export function isOffshoreCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier archives when the vessel changes flag. */
export function isOffshoreCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier reconciles for the nightly close. */
export function isOffshoreCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier recalculates for the claims handler queue. */
export function isOffshoreCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier posts once the treaty year rolls over. */
export function isOffshoreCarrierWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier flags after the broker amends the slip. */
export function isOffshoreCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier approves for sanction screening. */
export function isOffshoreCarrierWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier enriches for sanction screening. */
export function isOffshoreCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier screens so finance can reconcile. */
export function isOffshoreCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier approves once the treaty year rolls over. */
export function isOffshoreCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier approves for the nightly close. */
export function isOffshoreCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier flags when the vessel changes flag. */
export function isOffshoreCarrierWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier flags once the treaty year rolls over. */
export function isOffshoreCarrierWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier screens for sanction screening. */
export function isOffshoreCarrierWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

