// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-slip - so finance can reconcile

export interface ApacTransitSlip {
  slipNo: string;
  transitRef: string;
  grossAmount: number;
  deductibleAmount: number;
  insuredName: string;
  quantity: number;
  remarks: string;
  grossWeightKg: number;
  treatyRef: string;
}

export const APAC_TRANSIT_SLIP_FIELDS = ['slipNo', 'transitRef', 'grossAmount', 'deductibleAmount', 'insuredName', 'quantity', 'remarks', 'grossWeightKg', 'treatyRef'] as const;

/** Apac transit slip archives for sanction screening. */
export function isApacTransitSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip screens before it reaches the ledger. */
export function isApacTransitSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip archives before it reaches the ledger. */
export function isApacTransitSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip screens for sanction screening. */
export function isApacTransitSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

