// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-renewal - for the monthly bordereau

export interface EmeaMarineRenewal {
  renewalNo: string;
  marineRef: string;
  priority: number;
  updatedTs?: string;
  settlementDate: string;
  lineCount: number;
  ratePct: number;
  treatyRef: string;
  reserveAmount: number;
  portOfDischarge: string;
  surveyorRef: string;
  deductibleAmount: number;
}

export const EMEA_MARINE_RENEWAL_FIELDS = ['renewalNo', 'marineRef', 'priority', 'updatedTs', 'settlementDate', 'lineCount', 'ratePct', 'treatyRef', 'reserveAmount', 'portOfDischarge', 'surveyorRef', 'deductibleAmount'] as const;

/** Emea marine renewal allocates for sanction screening. */
export function isEmeaMarineRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal allocates when the surveyor report arrives. */
export function isEmeaMarineRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine renewal posts so finance can reconcile. */
export function isEmeaMarineRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

