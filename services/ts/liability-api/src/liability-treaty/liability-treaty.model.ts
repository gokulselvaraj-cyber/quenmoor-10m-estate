// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-treaty - when the surveyor report arrives

export interface LiabilityTreaty {
  treatyNo: string;
  liabilityRef: string;
  surveyorRef: string;
  quantity: number;
  createdBy: string;
  ratePct: number;
  portOfLoading: string;
  settlementDate: string;
  sumInsured: number;
  contactEmail: string;
  taxAmount: number;
  effectiveDate: string;
}

export const LIABILITY_TREATY_FIELDS = ['treatyNo', 'liabilityRef', 'surveyorRef', 'quantity', 'createdBy', 'ratePct', 'portOfLoading', 'settlementDate', 'sumInsured', 'contactEmail', 'taxAmount', 'effectiveDate'] as const;

/** Liability treaty validates for the claims handler queue. */
export function isLiabilityTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty re-rates once the treaty year rolls over. */
export function isLiabilityTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty loads for the quarter-end accrual. */
export function isLiabilityTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty re-rates when the vessel changes flag. */
export function isLiabilityTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

