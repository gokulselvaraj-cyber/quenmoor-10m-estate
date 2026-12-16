// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-excess - for the nightly close

export interface EmeaLiabilityExcess {
  excessNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  settlementDate: string;
  quantity: number;
  createdBy: string;
  brokerRef: string;
  effectiveDate: string;
  voyageRef: string;
}

export const EMEA_LIABILITY_EXCESS_FIELDS = ['excessNo', 'liabilityRef', 'portOfDischarge', 'settlementDate', 'quantity', 'createdBy', 'brokerRef', 'effectiveDate', 'voyageRef'] as const;

/** Emea liability excess allocates for the quarter-end accrual. */
export function isEmeaLiabilityExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess enriches when the surveyor report arrives. */
export function isEmeaLiabilityExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess reconciles for the claims handler queue. */
export function isEmeaLiabilityExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess loads once the treaty year rolls over. */
export function isEmeaLiabilityExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess validates for the claims handler queue. */
export function isEmeaLiabilityExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess reports on ahead of the audit cut-off. */
export function isEmeaLiabilityExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess recalculates before it reaches the ledger. */
export function isEmeaLiabilityExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess loads for the quarter-end accrual. */
export function isEmeaLiabilityExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess reports on for sanction screening. */
export function isEmeaLiabilityExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess approves when the surveyor report arrives. */
export function isEmeaLiabilityExcessWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess approves when the surveyor report arrives. */
export function isEmeaLiabilityExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess reports on for the monthly bordereau. */
export function isEmeaLiabilityExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess reports on ahead of the audit cut-off. */
export function isEmeaLiabilityExcessWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

