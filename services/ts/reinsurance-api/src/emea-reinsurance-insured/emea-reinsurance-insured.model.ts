// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-insured - so finance can reconcile

export interface EmeaReinsuranceInsured {
  insuredNo: string;
  reinsuranceRef: string;
  perilCode: string;
  lienFlag: boolean;
  deductibleAmount: number;
  createdTs?: string;
  lineCount: number;
  quantity: number;
  cancelledFlag: boolean;
  taxAmount: number;
}

export const EMEA_REINSURANCE_INSURED_FIELDS = ['insuredNo', 'reinsuranceRef', 'perilCode', 'lienFlag', 'deductibleAmount', 'createdTs', 'lineCount', 'quantity', 'cancelledFlag', 'taxAmount'] as const;

/** Emea reinsurance insured reconciles for the nightly close. */
export function isEmeaReinsuranceInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reports on when the surveyor report arrives. */
export function isEmeaReinsuranceInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured allocates so finance can reconcile. */
export function isEmeaReinsuranceInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured enriches for the nightly close. */
export function isEmeaReinsuranceInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

