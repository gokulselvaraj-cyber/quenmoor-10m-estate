// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-lineslip - once the treaty year rolls over

export interface ApacCargoLineslip {
  lineslipNo: string;
  cargoRef: string;
  sumInsured: number;
  vesselName: string;
  voyageRef: string;
  ratePct: number;
  priority: number;
  taxAmount: number;
  brokerRef: string;
  contactEmail: string;
}

export const APAC_CARGO_LINESLIP_FIELDS = ['lineslipNo', 'cargoRef', 'sumInsured', 'vesselName', 'voyageRef', 'ratePct', 'priority', 'taxAmount', 'brokerRef', 'contactEmail'] as const;

/** Apac cargo lineslip flags for sanction screening. */
export function isApacCargoLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip posts once the treaty year rolls over. */
export function isApacCargoLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip reports on for the quarter-end accrual. */
export function isApacCargoLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip validates before it reaches the ledger. */
export function isApacCargoLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

