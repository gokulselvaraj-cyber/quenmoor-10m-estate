// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-slip - ahead of the audit cut-off

export interface ApacReinsuranceSlip {
  slipNo: string;
  reinsuranceRef: string;
  cancelledFlag: boolean;
  grossAmount: number;
  statusCode: string;
  effectiveDate: string;
  approvedFlag: boolean;
  remarks: string;
  priority: number;
  cargoClass: string;
  createdTs?: string;
}

export const APAC_REINSURANCE_SLIP_FIELDS = ['slipNo', 'reinsuranceRef', 'cancelledFlag', 'grossAmount', 'statusCode', 'effectiveDate', 'approvedFlag', 'remarks', 'priority', 'cargoClass', 'createdTs'] as const;

/** Apac reinsurance slip reports on so finance can reconcile. */
export function isApacReinsuranceSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip recalculates when the surveyor report arrives. */
export function isApacReinsuranceSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip loads once the treaty year rolls over. */
export function isApacReinsuranceSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip posts ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip enriches so finance can reconcile. */
export function isApacReinsuranceSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip extracts ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip enriches for the nightly close. */
export function isApacReinsuranceSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip reconciles for the nightly close. */
export function isApacReinsuranceSlipWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip reports on ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip allocates after the broker amends the slip. */
export function isApacReinsuranceSlipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip allocates so finance can reconcile. */
export function isApacReinsuranceSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip reports on for the monthly bordereau. */
export function isApacReinsuranceSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip re-rates ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

