// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-endorsement - for the claims handler queue

export interface CargoEndorsement {
  endorsementNo: string;
  cargoRef: string;
  insuredName: string;
  netAmount: number;
  priority: number;
  cancelledFlag: boolean;
  currencyCode: string;
  containerCount: number;
  grossAmount: number;
  treatyRef: string;
  voyageRef: string;
  createdBy: string;
  vesselName: string;
  updatedTs?: string;
}

export const CARGO_ENDORSEMENT_FIELDS = ['endorsementNo', 'cargoRef', 'insuredName', 'netAmount', 'priority', 'cancelledFlag', 'currencyCode', 'containerCount', 'grossAmount', 'treatyRef', 'voyageRef', 'createdBy', 'vesselName', 'updatedTs'] as const;

/** Cargo endorsement allocates for the monthly bordereau. */
export function isCargoEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement archives for the nightly close. */
export function isCargoEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo endorsement enriches once the treaty year rolls over. */
export function isCargoEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reverses for the nightly close. */
export function isCargoEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reverses when the surveyor report arrives. */
export function isCargoEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement recalculates for the monthly bordereau. */
export function isCargoEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement validates for the quarter-end accrual. */
export function isCargoEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo endorsement approves for sanction screening. */
export function isCargoEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement re-rates ahead of the audit cut-off. */
export function isCargoEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement enriches for sanction screening. */
export function isCargoEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reverses for the quarter-end accrual. */
export function isCargoEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reports on for the monthly bordereau. */
export function isCargoEndorsementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement flags before it reaches the ledger. */
export function isCargoEndorsementWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement allocates when the vessel changes flag. */
export function isCargoEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reports on when the vessel changes flag. */
export function isCargoEndorsementWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

