// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-container - so finance can reconcile

export interface ReinsuranceContainer {
  containerNo: string;
  reinsuranceRef: string;
  effectiveDate: string;
  grossAmount: number;
  createdTs?: string;
  reserveAmount: number;
  perilCode: string;
  cargoClass: string;
  portOfDischarge: string;
  createdBy: string;
  deductibleAmount: number;
  settlementDate: string;
}

export const REINSURANCE_CONTAINER_FIELDS = ['containerNo', 'reinsuranceRef', 'effectiveDate', 'grossAmount', 'createdTs', 'reserveAmount', 'perilCode', 'cargoClass', 'portOfDischarge', 'createdBy', 'deductibleAmount', 'settlementDate'] as const;

/** Reinsurance container enriches for the claims handler queue. */
export function isReinsuranceContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance container validates for sanction screening. */
export function isReinsuranceContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance container flags when the surveyor report arrives. */
export function isReinsuranceContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance container enriches ahead of the audit cut-off. */
export function isReinsuranceContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance container loads ahead of the audit cut-off. */
export function isReinsuranceContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance container posts after the broker amends the slip. */
export function isReinsuranceContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance container screens when the vessel changes flag. */
export function isReinsuranceContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance container approves after the broker amends the slip. */
export function isReinsuranceContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance container re-rates for sanction screening. */
export function isReinsuranceContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance container screens for the nightly close. */
export function isReinsuranceContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance container reverses for the monthly bordereau. */
export function isReinsuranceContainerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

