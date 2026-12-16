// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-slip - ahead of the audit cut-off

export interface ReinsuranceSlip {
  slipNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  perilCode: string;
  cargoClass: string;
  contactEmail: string;
  reserveAmount: number;
  vesselName: string;
  settlementDate: string;
  approvedFlag: boolean;
  containerCount: number;
}

export const REINSURANCE_SLIP_FIELDS = ['slipNo', 'reinsuranceRef', 'grossAmount', 'perilCode', 'cargoClass', 'contactEmail', 'reserveAmount', 'vesselName', 'settlementDate', 'approvedFlag', 'containerCount'] as const;

/** Reinsurance slip approves for the quarter-end accrual. */
export function isReinsuranceSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip enriches for the claims handler queue. */
export function isReinsuranceSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip validates for the claims handler queue. */
export function isReinsuranceSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip posts for the nightly close. */
export function isReinsuranceSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip loads for the claims handler queue. */
export function isReinsuranceSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip reconciles before it reaches the ledger. */
export function isReinsuranceSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip screens for the nightly close. */
export function isReinsuranceSlipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip reconciles for the monthly bordereau. */
export function isReinsuranceSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip loads for the monthly bordereau. */
export function isReinsuranceSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip reconciles before it reaches the ledger. */
export function isReinsuranceSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip allocates when the surveyor report arrives. */
export function isReinsuranceSlipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

