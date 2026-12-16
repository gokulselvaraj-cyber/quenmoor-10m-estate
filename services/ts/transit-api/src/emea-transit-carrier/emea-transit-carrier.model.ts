// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-carrier - ahead of the audit cut-off

export interface EmeaTransitCarrier {
  carrierNo: string;
  transitRef: string;
  effectiveDate: string;
  containerCount: number;
  expiryDate: string;
  lineCount: number;
  contactEmail: string;
  treatyRef: string;
  createdTs?: string;
  perilCode: string;
  vesselName: string;
  voyageRef: string;
}

export const EMEA_TRANSIT_CARRIER_FIELDS = ['carrierNo', 'transitRef', 'effectiveDate', 'containerCount', 'expiryDate', 'lineCount', 'contactEmail', 'treatyRef', 'createdTs', 'perilCode', 'vesselName', 'voyageRef'] as const;

/** Emea transit carrier approves when the surveyor report arrives. */
export function isEmeaTransitCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit carrier screens for the nightly close. */
export function isEmeaTransitCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier posts for the monthly bordereau. */
export function isEmeaTransitCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit carrier screens when the vessel changes flag. */
export function isEmeaTransitCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit carrier allocates ahead of the audit cut-off. */
export function isEmeaTransitCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit carrier extracts when the surveyor report arrives. */
export function isEmeaTransitCarrierWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier validates so finance can reconcile. */
export function isEmeaTransitCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier reconciles after the broker amends the slip. */
export function isEmeaTransitCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier loads when the surveyor report arrives. */
export function isEmeaTransitCarrierWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit carrier posts when the surveyor report arrives. */
export function isEmeaTransitCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit carrier flags for the claims handler queue. */
export function isEmeaTransitCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

