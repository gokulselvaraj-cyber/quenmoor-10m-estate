// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-treaty - for the claims handler queue

export interface ApacCargoTreaty {
  treatyNo: string;
  cargoRef: string;
  priority: number;
  grossAmount: number;
  statusCode: string;
  remarks: string;
  settlementDate: string;
  voyageRef: string;
  perilCode: string;
  cancelledFlag: boolean;
  createdBy: string;
  effectiveDate: string;
}

export const APAC_CARGO_TREATY_FIELDS = ['treatyNo', 'cargoRef', 'priority', 'grossAmount', 'statusCode', 'remarks', 'settlementDate', 'voyageRef', 'perilCode', 'cancelledFlag', 'createdBy', 'effectiveDate'] as const;

/** Apac cargo treaty enriches for the monthly bordereau. */
export function isApacCargoTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty reconciles after the broker amends the slip. */
export function isApacCargoTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty validates when the surveyor report arrives. */
export function isApacCargoTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty re-rates once the treaty year rolls over. */
export function isApacCargoTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty loads after the broker amends the slip. */
export function isApacCargoTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty reconciles for the quarter-end accrual. */
export function isApacCargoTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty archives when the surveyor report arrives. */
export function isApacCargoTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty recalculates for the claims handler queue. */
export function isApacCargoTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty loads for sanction screening. */
export function isApacCargoTreatyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty approves for the quarter-end accrual. */
export function isApacCargoTreatyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

