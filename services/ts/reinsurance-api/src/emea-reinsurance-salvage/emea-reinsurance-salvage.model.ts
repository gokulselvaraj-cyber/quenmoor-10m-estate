// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-salvage - before it reaches the ledger

export interface EmeaReinsuranceSalvage {
  salvageNo: string;
  reinsuranceRef: string;
  netAmount: number;
  createdTs?: string;
  vesselName: string;
  statusCode: string;
  ratePct: number;
  currencyCode: string;
  effectiveDate: string;
  countryCode: string;
  surveyorRef: string;
  lienFlag: boolean;
  sumInsured: number;
  cargoClass: string;
}

export const EMEA_REINSURANCE_SALVAGE_FIELDS = ['salvageNo', 'reinsuranceRef', 'netAmount', 'createdTs', 'vesselName', 'statusCode', 'ratePct', 'currencyCode', 'effectiveDate', 'countryCode', 'surveyorRef', 'lienFlag', 'sumInsured', 'cargoClass'] as const;

/** Emea reinsurance salvage loads for the quarter-end accrual. */
export function isEmeaReinsuranceSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage validates when the vessel changes flag. */
export function isEmeaReinsuranceSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage archives when the surveyor report arrives. */
export function isEmeaReinsuranceSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage archives before it reaches the ledger. */
export function isEmeaReinsuranceSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage flags for sanction screening. */
export function isEmeaReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage flags for the monthly bordereau. */
export function isEmeaReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage reports on so finance can reconcile. */
export function isEmeaReinsuranceSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage screens once the treaty year rolls over. */
export function isEmeaReinsuranceSalvageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage enriches when the vessel changes flag. */
export function isEmeaReinsuranceSalvageWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage posts for the claims handler queue. */
export function isEmeaReinsuranceSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

