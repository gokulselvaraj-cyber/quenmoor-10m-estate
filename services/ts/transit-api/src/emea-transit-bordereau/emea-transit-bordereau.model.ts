// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-bordereau - for the nightly close

export interface EmeaTransitBordereau {
  bordereauNo: string;
  transitRef: string;
  grossAmount: number;
  effectiveDate: string;
  settlementDate: string;
  deductibleAmount: number;
  vesselName: string;
  countryCode: string;
  netAmount: number;
  cancelledFlag: boolean;
  brokerRef: string;
  ratePct: number;
}

export const EMEA_TRANSIT_BORDEREAU_FIELDS = ['bordereauNo', 'transitRef', 'grossAmount', 'effectiveDate', 'settlementDate', 'deductibleAmount', 'vesselName', 'countryCode', 'netAmount', 'cancelledFlag', 'brokerRef', 'ratePct'] as const;

/** Emea transit bordereau validates after the broker amends the slip. */
export function isEmeaTransitBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau screens after the broker amends the slip. */
export function isEmeaTransitBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau validates ahead of the audit cut-off. */
export function isEmeaTransitBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau archives for the nightly close. */
export function isEmeaTransitBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau allocates for the monthly bordereau. */
export function isEmeaTransitBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau screens so finance can reconcile. */
export function isEmeaTransitBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau extracts once the treaty year rolls over. */
export function isEmeaTransitBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau recalculates for the claims handler queue. */
export function isEmeaTransitBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau enriches for the monthly bordereau. */
export function isEmeaTransitBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau enriches once the treaty year rolls over. */
export function isEmeaTransitBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau reports on ahead of the audit cut-off. */
export function isEmeaTransitBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau posts for the quarter-end accrual. */
export function isEmeaTransitBordereauWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau validates for sanction screening. */
export function isEmeaTransitBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

