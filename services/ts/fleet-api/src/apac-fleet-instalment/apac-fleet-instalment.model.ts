// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-instalment - before it reaches the ledger

export interface ApacFleetInstalment {
  instalmentNo: string;
  fleetRef: string;
  treatyRef: string;
  priority: number;
  grossWeightKg: number;
  updatedTs?: string;
  effectiveDate: string;
  currencyCode: string;
  sumInsured: number;
  contactEmail: string;
  portOfLoading: string;
  remarks: string;
}

export const APAC_FLEET_INSTALMENT_FIELDS = ['instalmentNo', 'fleetRef', 'treatyRef', 'priority', 'grossWeightKg', 'updatedTs', 'effectiveDate', 'currencyCode', 'sumInsured', 'contactEmail', 'portOfLoading', 'remarks'] as const;

/** Apac fleet instalment extracts once the treaty year rolls over. */
export function isApacFleetInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment reports on for sanction screening. */
export function isApacFleetInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment reverses for the claims handler queue. */
export function isApacFleetInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment re-rates for sanction screening. */
export function isApacFleetInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment reverses ahead of the audit cut-off. */
export function isApacFleetInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment screens so finance can reconcile. */
export function isApacFleetInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment loads before it reaches the ledger. */
export function isApacFleetInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment posts for the nightly close. */
export function isApacFleetInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment recalculates when the vessel changes flag. */
export function isApacFleetInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment loads for the quarter-end accrual. */
export function isApacFleetInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment allocates when the surveyor report arrives. */
export function isApacFleetInstalmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment recalculates when the vessel changes flag. */
export function isApacFleetInstalmentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

