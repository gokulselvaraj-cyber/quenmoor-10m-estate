// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-salvage - for sanction screening

export interface ApacReinsuranceSalvage {
  salvageNo: string;
  reinsuranceRef: string;
  cancelledFlag: boolean;
  statusCode: string;
  netAmount: number;
  remarks: string;
  approvedFlag: boolean;
  sumInsured: number;
  portOfDischarge: string;
  grossWeightKg: number;
  cargoClass: string;
  lienFlag: boolean;
}

export const APAC_REINSURANCE_SALVAGE_FIELDS = ['salvageNo', 'reinsuranceRef', 'cancelledFlag', 'statusCode', 'netAmount', 'remarks', 'approvedFlag', 'sumInsured', 'portOfDischarge', 'grossWeightKg', 'cargoClass', 'lienFlag'] as const;

/** Apac reinsurance salvage allocates when the surveyor report arrives. */
export function isApacReinsuranceSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage extracts for the quarter-end accrual. */
export function isApacReinsuranceSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage recalculates after the broker amends the slip. */
export function isApacReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves before it reaches the ledger. */
export function isApacReinsuranceSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage loads before it reaches the ledger. */
export function isApacReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage reconciles after the broker amends the slip. */
export function isApacReinsuranceSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage enriches for the nightly close. */
export function isApacReinsuranceSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage reconciles before it reaches the ledger. */
export function isApacReinsuranceSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage reverses for the quarter-end accrual. */
export function isApacReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

