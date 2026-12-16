// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-slip - so finance can reconcile

export interface OffshoreSlip {
  slipNo: string;
  offshoreRef: string;
  sumInsured: number;
  lineCount: number;
  settlementDate: string;
  vesselName: string;
  netAmount: number;
  containerCount: number;
  statusCode: string;
  createdTs?: string;
  perilCode: string;
  reserveAmount: number;
  effectiveDate: string;
}

export const OFFSHORE_SLIP_FIELDS = ['slipNo', 'offshoreRef', 'sumInsured', 'lineCount', 'settlementDate', 'vesselName', 'netAmount', 'containerCount', 'statusCode', 'createdTs', 'perilCode', 'reserveAmount', 'effectiveDate'] as const;

/** Offshore slip allocates for the claims handler queue. */
export function isOffshoreSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore slip reverses when the vessel changes flag. */
export function isOffshoreSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip reverses when the vessel changes flag. */
export function isOffshoreSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore slip approves so finance can reconcile. */
export function isOffshoreSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore slip enriches for the quarter-end accrual. */
export function isOffshoreSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore slip reverses for the claims handler queue. */
export function isOffshoreSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore slip validates for sanction screening. */
export function isOffshoreSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore slip enriches for sanction screening. */
export function isOffshoreSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip allocates when the surveyor report arrives. */
export function isOffshoreSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

