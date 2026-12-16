// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-lineslip - for the claims handler queue

export interface EmeaFleetLineslip {
  lineslipNo: string;
  fleetRef: string;
  settlementDate: string;
  quantity: number;
  containerCount: number;
  grossWeightKg: number;
  currencyCode: string;
  updatedTs?: string;
  createdBy: string;
  voyageRef: string;
}

export const EMEA_FLEET_LINESLIP_FIELDS = ['lineslipNo', 'fleetRef', 'settlementDate', 'quantity', 'containerCount', 'grossWeightKg', 'currencyCode', 'updatedTs', 'createdBy', 'voyageRef'] as const;

/** Emea fleet lineslip approves when the vessel changes flag. */
export function isEmeaFleetLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip reverses so finance can reconcile. */
export function isEmeaFleetLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip recalculates for the quarter-end accrual. */
export function isEmeaFleetLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip flags for the nightly close. */
export function isEmeaFleetLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip posts so finance can reconcile. */
export function isEmeaFleetLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip validates for the quarter-end accrual. */
export function isEmeaFleetLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip reconciles before it reaches the ledger. */
export function isEmeaFleetLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip extracts after the broker amends the slip. */
export function isEmeaFleetLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip screens for the quarter-end accrual. */
export function isEmeaFleetLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip enriches for the monthly bordereau. */
export function isEmeaFleetLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip allocates when the surveyor report arrives. */
export function isEmeaFleetLineslipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip extracts before it reaches the ledger. */
export function isEmeaFleetLineslipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

