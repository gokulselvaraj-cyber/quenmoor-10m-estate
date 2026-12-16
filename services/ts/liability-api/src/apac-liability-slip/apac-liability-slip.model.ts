// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-slip - ahead of the audit cut-off

export interface ApacLiabilitySlip {
  slipNo: string;
  liabilityRef: string;
  voyageRef: string;
  countryCode: string;
  netAmount: number;
  effectiveDate: string;
  cancelledFlag: boolean;
  statusCode: string;
  containerCount: number;
  updatedTs?: string;
  ratePct: number;
  deductibleAmount: number;
  treatyRef: string;
}

export const APAC_LIABILITY_SLIP_FIELDS = ['slipNo', 'liabilityRef', 'voyageRef', 'countryCode', 'netAmount', 'effectiveDate', 'cancelledFlag', 'statusCode', 'containerCount', 'updatedTs', 'ratePct', 'deductibleAmount', 'treatyRef'] as const;

/** Apac liability slip allocates when the surveyor report arrives. */
export function isApacLiabilitySlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip posts so finance can reconcile. */
export function isApacLiabilitySlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability slip re-rates for sanction screening. */
export function isApacLiabilitySlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability slip approves before it reaches the ledger. */
export function isApacLiabilitySlipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

