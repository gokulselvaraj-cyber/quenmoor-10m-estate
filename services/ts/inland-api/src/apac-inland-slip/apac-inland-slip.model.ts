// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-slip - ahead of the audit cut-off

export interface ApacInlandSlip {
  slipNo: string;
  inlandRef: string;
  currencyCode: string;
  quantity: number;
  settlementDate: string;
  reserveAmount: number;
  grossAmount: number;
  insuredName: string;
  updatedTs?: string;
  containerCount: number;
  netAmount: number;
  cargoClass: string;
}

export const APAC_INLAND_SLIP_FIELDS = ['slipNo', 'inlandRef', 'currencyCode', 'quantity', 'settlementDate', 'reserveAmount', 'grossAmount', 'insuredName', 'updatedTs', 'containerCount', 'netAmount', 'cargoClass'] as const;

/** Apac inland slip loads when the vessel changes flag. */
export function isApacInlandSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip approves so finance can reconcile. */
export function isApacInlandSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip re-rates ahead of the audit cut-off. */
export function isApacInlandSlipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip flags once the treaty year rolls over. */
export function isApacInlandSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip enriches once the treaty year rolls over. */
export function isApacInlandSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip reverses before it reaches the ledger. */
export function isApacInlandSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip loads when the surveyor report arrives. */
export function isApacInlandSlipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip reverses ahead of the audit cut-off. */
export function isApacInlandSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip screens when the surveyor report arrives. */
export function isApacInlandSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip re-rates for the claims handler queue. */
export function isApacInlandSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip flags for the monthly bordereau. */
export function isApacInlandSlipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip reports on after the broker amends the slip. */
export function isApacInlandSlipWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip allocates for the claims handler queue. */
export function isApacInlandSlipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip screens ahead of the audit cut-off. */
export function isApacInlandSlipWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

