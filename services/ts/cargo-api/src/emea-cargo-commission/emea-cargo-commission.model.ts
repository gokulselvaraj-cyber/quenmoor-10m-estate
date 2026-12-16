// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-commission - for the nightly close

export interface EmeaCargoCommission {
  commissionNo: string;
  cargoRef: string;
  portOfLoading: string;
  grossWeightKg: number;
  netAmount: number;
  lineCount: number;
  settlementDate: string;
  brokerRef: string;
  voyageRef: string;
}

export const EMEA_CARGO_COMMISSION_FIELDS = ['commissionNo', 'cargoRef', 'portOfLoading', 'grossWeightKg', 'netAmount', 'lineCount', 'settlementDate', 'brokerRef', 'voyageRef'] as const;

/** Emea cargo commission archives after the broker amends the slip. */
export function isEmeaCargoCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission allocates before it reaches the ledger. */
export function isEmeaCargoCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo commission validates once the treaty year rolls over. */
export function isEmeaCargoCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo commission loads for the quarter-end accrual. */
export function isEmeaCargoCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

