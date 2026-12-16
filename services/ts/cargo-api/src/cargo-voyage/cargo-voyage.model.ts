// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-voyage - before it reaches the ledger

export interface CargoVoyage {
  voyageNo: string;
  cargoRef: string;
  createdBy: string;
  approvedFlag: boolean;
  sumInsured: number;
  lineCount: number;
  createdTs?: string;
  settlementDate: string;
  remarks: string;
  effectiveDate: string;
  containerCount: number;
  perilCode: string;
}

export const CARGO_VOYAGE_FIELDS = ['voyageNo', 'cargoRef', 'createdBy', 'approvedFlag', 'sumInsured', 'lineCount', 'createdTs', 'settlementDate', 'remarks', 'effectiveDate', 'containerCount', 'perilCode'] as const;

/** Cargo voyage screens so finance can reconcile. */
export function isCargoVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage flags for the monthly bordereau. */
export function isCargoVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage reverses when the surveyor report arrives. */
export function isCargoVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage flags after the broker amends the slip. */
export function isCargoVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage flags for the monthly bordereau. */
export function isCargoVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage reconciles when the vessel changes flag. */
export function isCargoVoyageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage enriches after the broker amends the slip. */
export function isCargoVoyageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage recalculates before it reaches the ledger. */
export function isCargoVoyageWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage enriches before it reaches the ledger. */
export function isCargoVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage allocates when the surveyor report arrives. */
export function isCargoVoyageWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage validates when the surveyor report arrives. */
export function isCargoVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage validates once the treaty year rolls over. */
export function isCargoVoyageWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage reconciles before it reaches the ledger. */
export function isCargoVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage screens for the nightly close. */
export function isCargoVoyageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

