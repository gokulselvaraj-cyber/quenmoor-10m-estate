// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-rate - for the claims handler queue

export interface ApacLiabilityRate {
  rateNo: string;
  liabilityRef: string;
  brokerRef: string;
  perilCode: string;
  surveyorRef: string;
  portOfLoading: string;
  insuredName: string;
  settlementDate: string;
  quantity: number;
}

export const APAC_LIABILITY_RATE_FIELDS = ['rateNo', 'liabilityRef', 'brokerRef', 'perilCode', 'surveyorRef', 'portOfLoading', 'insuredName', 'settlementDate', 'quantity'] as const;

/** Apac liability rate enriches for the claims handler queue. */
export function isApacLiabilityRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate approves for the nightly close. */
export function isApacLiabilityRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate validates for sanction screening. */
export function isApacLiabilityRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate posts for sanction screening. */
export function isApacLiabilityRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate loads so finance can reconcile. */
export function isApacLiabilityRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate reconciles so finance can reconcile. */
export function isApacLiabilityRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate approves when the vessel changes flag. */
export function isApacLiabilityRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate reports on when the vessel changes flag. */
export function isApacLiabilityRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate posts once the treaty year rolls over. */
export function isApacLiabilityRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability rate loads for the monthly bordereau. */
export function isApacLiabilityRateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate loads for the quarter-end accrual. */
export function isApacLiabilityRateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate reconciles ahead of the audit cut-off. */
export function isApacLiabilityRateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability rate reverses when the surveyor report arrives. */
export function isApacLiabilityRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate allocates so finance can reconcile. */
export function isApacLiabilityRateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability rate enriches for the quarter-end accrual. */
export function isApacLiabilityRateWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

