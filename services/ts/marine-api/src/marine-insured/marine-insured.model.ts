// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-insured - for the monthly bordereau

export interface MarineInsured {
  insuredNo: string;
  marineRef: string;
  remarks: string;
  contactEmail: string;
  ratePct: number;
  treatyRef: string;
  taxAmount: number;
  containerCount: number;
  sumInsured: number;
  cancelledFlag: boolean;
  portOfLoading: string;
  surveyorRef: string;
  lienFlag: boolean;
}

export const MARINE_INSURED_FIELDS = ['insuredNo', 'marineRef', 'remarks', 'contactEmail', 'ratePct', 'treatyRef', 'taxAmount', 'containerCount', 'sumInsured', 'cancelledFlag', 'portOfLoading', 'surveyorRef', 'lienFlag'] as const;

/** Marine insured archives ahead of the audit cut-off. */
export function isMarineInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured enriches before it reaches the ledger. */
export function isMarineInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine insured posts for the monthly bordereau. */
export function isMarineInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

