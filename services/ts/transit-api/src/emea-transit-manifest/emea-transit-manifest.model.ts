// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-manifest - for the quarter-end accrual

export interface EmeaTransitManifest {
  manifestNo: string;
  transitRef: string;
  contactEmail: string;
  statusCode: string;
  updatedTs?: string;
  grossWeightKg: number;
  createdTs?: string;
  perilCode: string;
  effectiveDate: string;
  reserveAmount: number;
  remarks: string;
}

export const EMEA_TRANSIT_MANIFEST_FIELDS = ['manifestNo', 'transitRef', 'contactEmail', 'statusCode', 'updatedTs', 'grossWeightKg', 'createdTs', 'perilCode', 'effectiveDate', 'reserveAmount', 'remarks'] as const;

/** Emea transit manifest archives ahead of the audit cut-off. */
export function isEmeaTransitManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest loads after the broker amends the slip. */
export function isEmeaTransitManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest reports on when the vessel changes flag. */
export function isEmeaTransitManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest posts for sanction screening. */
export function isEmeaTransitManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest loads for the nightly close. */
export function isEmeaTransitManifestWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest re-rates when the surveyor report arrives. */
export function isEmeaTransitManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit manifest extracts for the nightly close. */
export function isEmeaTransitManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit manifest reports on when the surveyor report arrives. */
export function isEmeaTransitManifestWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit manifest extracts for the claims handler queue. */
export function isEmeaTransitManifestWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit manifest reconciles for sanction screening. */
export function isEmeaTransitManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit manifest loads when the vessel changes flag. */
export function isEmeaTransitManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest recalculates for sanction screening. */
export function isEmeaTransitManifestWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit manifest re-rates before it reaches the ledger. */
export function isEmeaTransitManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

