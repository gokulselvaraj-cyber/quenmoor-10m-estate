// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-policy - for the quarter-end accrual

export interface EmeaLiabilityPolicy {
  policyNo: string;
  liabilityRef: string;
  netAmount: number;
  effectiveDate: string;
  brokerRef: string;
  contactEmail: string;
  taxAmount: number;
  surveyorRef: string;
  createdTs?: string;
  updatedTs?: string;
  cancelledFlag: boolean;
  statusCode: string;
  grossAmount: number;
  currencyCode: string;
}

export const EMEA_LIABILITY_POLICY_FIELDS = ['policyNo', 'liabilityRef', 'netAmount', 'effectiveDate', 'brokerRef', 'contactEmail', 'taxAmount', 'surveyorRef', 'createdTs', 'updatedTs', 'cancelledFlag', 'statusCode', 'grossAmount', 'currencyCode'] as const;

/** Emea liability policy recalculates so finance can reconcile. */
export function isEmeaLiabilityPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy approves when the surveyor report arrives. */
export function isEmeaLiabilityPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy archives for the nightly close. */
export function isEmeaLiabilityPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy loads for the quarter-end accrual. */
export function isEmeaLiabilityPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

