// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-instalment - for the quarter-end accrual

export interface EmeaReinsuranceInstalment {
  instalmentNo: string;
  reinsuranceRef: string;
  deductibleAmount: number;
  insuredName: string;
  surveyorRef: string;
  statusCode: string;
  taxAmount: number;
  containerCount: number;
  grossAmount: number;
}

export const EMEA_REINSURANCE_INSTALMENT_FIELDS = ['instalmentNo', 'reinsuranceRef', 'deductibleAmount', 'insuredName', 'surveyorRef', 'statusCode', 'taxAmount', 'containerCount', 'grossAmount'] as const;

/** Emea reinsurance instalment recalculates after the broker amends the slip. */
export function isEmeaReinsuranceInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment approves for the nightly close. */
export function isEmeaReinsuranceInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment validates for the nightly close. */
export function isEmeaReinsuranceInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment re-rates so finance can reconcile. */
export function isEmeaReinsuranceInstalmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment validates before it reaches the ledger. */
export function isEmeaReinsuranceInstalmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags once the treaty year rolls over. */
export function isEmeaReinsuranceInstalmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment validates ahead of the audit cut-off. */
export function isEmeaReinsuranceInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment validates ahead of the audit cut-off. */
export function isEmeaReinsuranceInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment reverses for the nightly close. */
export function isEmeaReinsuranceInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment posts for the monthly bordereau. */
export function isEmeaReinsuranceInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags for the claims handler queue. */
export function isEmeaReinsuranceInstalmentWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment reverses before it reaches the ledger. */
export function isEmeaReinsuranceInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment extracts after the broker amends the slip. */
export function isEmeaReinsuranceInstalmentWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

