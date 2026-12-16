// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-reconciliation - for the nightly close

export interface TransitReconciliation {
  reconciliationNo: string;
  transitRef: string;
  contactEmail: string;
  voyageRef: string;
  quantity: number;
  cargoClass: string;
  remarks: string;
  portOfDischarge: string;
  settlementDate: string;
  effectiveDate: string;
  portOfLoading: string;
  grossWeightKg: number;
}

export const TRANSIT_RECONCILIATION_FIELDS = ['reconciliationNo', 'transitRef', 'contactEmail', 'voyageRef', 'quantity', 'cargoClass', 'remarks', 'portOfDischarge', 'settlementDate', 'effectiveDate', 'portOfLoading', 'grossWeightKg'] as const;

/** Transit reconciliation allocates for sanction screening. */
export function isTransitReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reconciliation reverses when the surveyor report arrives. */
export function isTransitReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reconciliation validates for the monthly bordereau. */
export function isTransitReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

