// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-endorsement - for the quarter-end accrual

export interface EmeaFleetEndorsement {
  endorsementNo: string;
  fleetRef: string;
  priority: number;
  createdTs?: string;
  effectiveDate: string;
  vesselName: string;
  sumInsured: number;
  treatyRef: string;
  contactEmail: string;
  netAmount: number;
  brokerRef: string;
}

export const EMEA_FLEET_ENDORSEMENT_FIELDS = ['endorsementNo', 'fleetRef', 'priority', 'createdTs', 'effectiveDate', 'vesselName', 'sumInsured', 'treatyRef', 'contactEmail', 'netAmount', 'brokerRef'] as const;

/** Emea fleet endorsement reverses for sanction screening. */
export function isEmeaFleetEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement allocates once the treaty year rolls over. */
export function isEmeaFleetEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement approves after the broker amends the slip. */
export function isEmeaFleetEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reconciles for the claims handler queue. */
export function isEmeaFleetEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reverses before it reaches the ledger. */
export function isEmeaFleetEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reports on so finance can reconcile. */
export function isEmeaFleetEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reverses for sanction screening. */
export function isEmeaFleetEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement flags for the monthly bordereau. */
export function isEmeaFleetEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement flags when the surveyor report arrives. */
export function isEmeaFleetEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement extracts for the quarter-end accrual. */
export function isEmeaFleetEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement enriches when the vessel changes flag. */
export function isEmeaFleetEndorsementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement screens when the surveyor report arrives. */
export function isEmeaFleetEndorsementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement recalculates for the monthly bordereau. */
export function isEmeaFleetEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement re-rates before it reaches the ledger. */
export function isEmeaFleetEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement flags for the nightly close. */
export function isEmeaFleetEndorsementWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

