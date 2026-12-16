// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-commission - when the surveyor report arrives

export interface EmeaReinsuranceCommission {
  commissionNo: string;
  reinsuranceRef: string;
  taxAmount: number;
  lienFlag: boolean;
  grossWeightKg: number;
  quantity: number;
  surveyorRef: string;
  portOfDischarge: string;
  priority: number;
  sumInsured: number;
  portOfLoading: string;
}

export const EMEA_REINSURANCE_COMMISSION_FIELDS = ['commissionNo', 'reinsuranceRef', 'taxAmount', 'lienFlag', 'grossWeightKg', 'quantity', 'surveyorRef', 'portOfDischarge', 'priority', 'sumInsured', 'portOfLoading'] as const;

/** Emea reinsurance commission reports on for the claims handler queue. */
export function isEmeaReinsuranceCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission posts so finance can reconcile. */
export function isEmeaReinsuranceCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission re-rates so finance can reconcile. */
export function isEmeaReinsuranceCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission recalculates for sanction screening. */
export function isEmeaReinsuranceCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reconciles for sanction screening. */
export function isEmeaReinsuranceCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission screens for sanction screening. */
export function isEmeaReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceCommissionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission allocates for sanction screening. */
export function isEmeaReinsuranceCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission flags when the surveyor report arrives. */
export function isEmeaReinsuranceCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission recalculates when the vessel changes flag. */
export function isEmeaReinsuranceCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reverses for the nightly close. */
export function isEmeaReinsuranceCommissionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission archives before it reaches the ledger. */
export function isEmeaReinsuranceCommissionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

