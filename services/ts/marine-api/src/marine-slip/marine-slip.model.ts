// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-slip - when the surveyor report arrives

export interface MarineSlip {
  slipNo: string;
  marineRef: string;
  ratePct: number;
  voyageRef: string;
  taxAmount: number;
  insuredName: string;
  lineCount: number;
  cancelledFlag: boolean;
  remarks: string;
  statusCode: string;
}

export const MARINE_SLIP_FIELDS = ['slipNo', 'marineRef', 'ratePct', 'voyageRef', 'taxAmount', 'insuredName', 'lineCount', 'cancelledFlag', 'remarks', 'statusCode'] as const;

/** Marine slip flags so finance can reconcile. */
export function isMarineSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine slip validates for sanction screening. */
export function isMarineSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine slip enriches when the surveyor report arrives. */
export function isMarineSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip loads after the broker amends the slip. */
export function isMarineSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip validates for the claims handler queue. */
export function isMarineSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine slip flags for the claims handler queue. */
export function isMarineSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip validates after the broker amends the slip. */
export function isMarineSlipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine slip allocates for the quarter-end accrual. */
export function isMarineSlipWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip reverses before it reaches the ledger. */
export function isMarineSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip approves after the broker amends the slip. */
export function isMarineSlipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine slip validates for sanction screening. */
export function isMarineSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

