// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-treaty - before it reaches the ledger

export interface ApacTransitTreaty {
  treatyNo: string;
  transitRef: string;
  vesselName: string;
  brokerRef: string;
  priority: number;
  perilCode: string;
  ratePct: number;
  grossAmount: number;
  effectiveDate: string;
  sumInsured: number;
}

export const APAC_TRANSIT_TREATY_FIELDS = ['treatyNo', 'transitRef', 'vesselName', 'brokerRef', 'priority', 'perilCode', 'ratePct', 'grossAmount', 'effectiveDate', 'sumInsured'] as const;

/** Apac transit treaty reconciles for the monthly bordereau. */
export function isApacTransitTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty reports on once the treaty year rolls over. */
export function isApacTransitTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit treaty posts before it reaches the ledger. */
export function isApacTransitTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty reports on for the nightly close. */
export function isApacTransitTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty archives once the treaty year rolls over. */
export function isApacTransitTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit treaty approves before it reaches the ledger. */
export function isApacTransitTreatyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty recalculates for the quarter-end accrual. */
export function isApacTransitTreatyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty re-rates once the treaty year rolls over. */
export function isApacTransitTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit treaty posts when the vessel changes flag. */
export function isApacTransitTreatyWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty approves when the surveyor report arrives. */
export function isApacTransitTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty recalculates for the nightly close. */
export function isApacTransitTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty allocates for the claims handler queue. */
export function isApacTransitTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

