// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-slip - for the claims handler queue

export interface EmeaOffshoreSlip {
  slipNo: string;
  offshoreRef: string;
  settlementDate: string;
  countryCode: string;
  treatyRef: string;
  ratePct: number;
  containerCount: number;
  effectiveDate: string;
  cargoClass: string;
  priority: number;
  approvedFlag: boolean;
  grossAmount: number;
}

export const EMEA_OFFSHORE_SLIP_FIELDS = ['slipNo', 'offshoreRef', 'settlementDate', 'countryCode', 'treatyRef', 'ratePct', 'containerCount', 'effectiveDate', 'cargoClass', 'priority', 'approvedFlag', 'grossAmount'] as const;

/** Emea offshore slip flags before it reaches the ledger. */
export function isEmeaOffshoreSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip recalculates for sanction screening. */
export function isEmeaOffshoreSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip enriches for the monthly bordereau. */
export function isEmeaOffshoreSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip allocates once the treaty year rolls over. */
export function isEmeaOffshoreSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip approves for the monthly bordereau. */
export function isEmeaOffshoreSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip reverses ahead of the audit cut-off. */
export function isEmeaOffshoreSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip approves for the monthly bordereau. */
export function isEmeaOffshoreSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip screens for the nightly close. */
export function isEmeaOffshoreSlipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip screens when the surveyor report arrives. */
export function isEmeaOffshoreSlipWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip posts when the surveyor report arrives. */
export function isEmeaOffshoreSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip validates when the surveyor report arrives. */
export function isEmeaOffshoreSlipWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip loads once the treaty year rolls over. */
export function isEmeaOffshoreSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore slip flags once the treaty year rolls over. */
export function isEmeaOffshoreSlipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip extracts before it reaches the ledger. */
export function isEmeaOffshoreSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip recalculates so finance can reconcile. */
export function isEmeaOffshoreSlipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

