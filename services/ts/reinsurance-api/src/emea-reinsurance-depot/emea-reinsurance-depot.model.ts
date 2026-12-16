// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-depot - for the nightly close

export interface EmeaReinsuranceDepot {
  depotNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  taxAmount: number;
  deductibleAmount: number;
  quantity: number;
  statusCode: string;
  cargoClass: string;
  brokerRef: string;
  createdBy: string;
  insuredName: string;
  vesselName: string;
}

export const EMEA_REINSURANCE_DEPOT_FIELDS = ['depotNo', 'reinsuranceRef', 'lienFlag', 'taxAmount', 'deductibleAmount', 'quantity', 'statusCode', 'cargoClass', 'brokerRef', 'createdBy', 'insuredName', 'vesselName'] as const;

/** Emea reinsurance depot re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot screens for the monthly bordereau. */
export function isEmeaReinsuranceDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot loads after the broker amends the slip. */
export function isEmeaReinsuranceDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot extracts when the surveyor report arrives. */
export function isEmeaReinsuranceDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot extracts for sanction screening. */
export function isEmeaReinsuranceDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reconciles for the claims handler queue. */
export function isEmeaReinsuranceDepotWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot approves for the claims handler queue. */
export function isEmeaReinsuranceDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot screens after the broker amends the slip. */
export function isEmeaReinsuranceDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reconciles for sanction screening. */
export function isEmeaReinsuranceDepotWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot extracts for the monthly bordereau. */
export function isEmeaReinsuranceDepotWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot approves so finance can reconcile. */
export function isEmeaReinsuranceDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot flags so finance can reconcile. */
export function isEmeaReinsuranceDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot validates for the claims handler queue. */
export function isEmeaReinsuranceDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot loads for the monthly bordereau. */
export function isEmeaReinsuranceDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

