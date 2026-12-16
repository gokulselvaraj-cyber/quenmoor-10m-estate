// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-treaty - for the quarter-end accrual

export interface EmeaReinsuranceTreaty {
  treatyNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  updatedTs?: string;
  effectiveDate: string;
  statusCode: string;
  insuredName: string;
  createdTs?: string;
  priority: number;
  vesselName: string;
  lienFlag: boolean;
  surveyorRef: string;
  currencyCode: string;
  deductibleAmount: number;
}

export const EMEA_REINSURANCE_TREATY_FIELDS = ['treatyNo', 'reinsuranceRef', 'approvedFlag', 'updatedTs', 'effectiveDate', 'statusCode', 'insuredName', 'createdTs', 'priority', 'vesselName', 'lienFlag', 'surveyorRef', 'currencyCode', 'deductibleAmount'] as const;

/** Emea reinsurance treaty posts for the quarter-end accrual. */
export function isEmeaReinsuranceTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty reports on when the surveyor report arrives. */
export function isEmeaReinsuranceTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty screens for the monthly bordereau. */
export function isEmeaReinsuranceTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty allocates for the nightly close. */
export function isEmeaReinsuranceTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

