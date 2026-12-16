// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-slip - for the quarter-end accrual

export interface EmeaTransitSlip {
  slipNo: string;
  transitRef: string;
  quantity: number;
  cargoClass: string;
  sumInsured: number;
  deductibleAmount: number;
  grossWeightKg: number;
  taxAmount: number;
  portOfLoading: string;
}

export const EMEA_TRANSIT_SLIP_FIELDS = ['slipNo', 'transitRef', 'quantity', 'cargoClass', 'sumInsured', 'deductibleAmount', 'grossWeightKg', 'taxAmount', 'portOfLoading'] as const;

/** Emea transit slip loads so finance can reconcile. */
export function isEmeaTransitSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip allocates for sanction screening. */
export function isEmeaTransitSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip flags after the broker amends the slip. */
export function isEmeaTransitSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip validates for the nightly close. */
export function isEmeaTransitSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit slip loads for the monthly bordereau. */
export function isEmeaTransitSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip validates for the monthly bordereau. */
export function isEmeaTransitSlipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip allocates when the surveyor report arrives. */
export function isEmeaTransitSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

