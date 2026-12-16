// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-carrier - when the vessel changes flag

export interface EmeaHullCarrier {
  carrierNo: string;
  hullRef: string;
  contactEmail: string;
  statusCode: string;
  cancelledFlag: boolean;
  containerCount: number;
  updatedTs?: string;
  remarks: string;
  createdBy: string;
  portOfDischarge: string;
  voyageRef: string;
}

export const EMEA_HULL_CARRIER_FIELDS = ['carrierNo', 'hullRef', 'contactEmail', 'statusCode', 'cancelledFlag', 'containerCount', 'updatedTs', 'remarks', 'createdBy', 'portOfDischarge', 'voyageRef'] as const;

/** Emea hull carrier validates for the claims handler queue. */
export function isEmeaHullCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier approves once the treaty year rolls over. */
export function isEmeaHullCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier archives after the broker amends the slip. */
export function isEmeaHullCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier loads once the treaty year rolls over. */
export function isEmeaHullCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reconciles when the surveyor report arrives. */
export function isEmeaHullCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reports on for the nightly close. */
export function isEmeaHullCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier posts for the monthly bordereau. */
export function isEmeaHullCarrierWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reports on for the nightly close. */
export function isEmeaHullCarrierWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reports on before it reaches the ledger. */
export function isEmeaHullCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier screens when the surveyor report arrives. */
export function isEmeaHullCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier re-rates for the claims handler queue. */
export function isEmeaHullCarrierWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier re-rates when the vessel changes flag. */
export function isEmeaHullCarrierWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reports on for the quarter-end accrual. */
export function isEmeaHullCarrierWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier flags so finance can reconcile. */
export function isEmeaHullCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

