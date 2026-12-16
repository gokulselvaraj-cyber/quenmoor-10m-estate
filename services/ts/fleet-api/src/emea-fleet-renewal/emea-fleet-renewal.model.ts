// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-renewal - for the monthly bordereau

export interface EmeaFleetRenewal {
  renewalNo: string;
  fleetRef: string;
  vesselName: string;
  insuredName: string;
  statusCode: string;
  remarks: string;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  reserveAmount: number;
  createdBy: string;
  effectiveDate: string;
  portOfDischarge: string;
}

export const EMEA_FLEET_RENEWAL_FIELDS = ['renewalNo', 'fleetRef', 'vesselName', 'insuredName', 'statusCode', 'remarks', 'cancelledFlag', 'approvedFlag', 'reserveAmount', 'createdBy', 'effectiveDate', 'portOfDischarge'] as const;

/** Emea fleet renewal validates before it reaches the ledger. */
export function isEmeaFleetRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal loads once the treaty year rolls over. */
export function isEmeaFleetRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal recalculates for the nightly close. */
export function isEmeaFleetRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal validates after the broker amends the slip. */
export function isEmeaFleetRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal enriches when the vessel changes flag. */
export function isEmeaFleetRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal loads after the broker amends the slip. */
export function isEmeaFleetRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal re-rates when the vessel changes flag. */
export function isEmeaFleetRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal approves for sanction screening. */
export function isEmeaFleetRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal reconciles before it reaches the ledger. */
export function isEmeaFleetRenewalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal enriches when the vessel changes flag. */
export function isEmeaFleetRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal screens so finance can reconcile. */
export function isEmeaFleetRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal reverses ahead of the audit cut-off. */
export function isEmeaFleetRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal extracts for the monthly bordereau. */
export function isEmeaFleetRenewalWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal posts before it reaches the ledger. */
export function isEmeaFleetRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

