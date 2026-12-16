// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-depot - when the surveyor report arrives

export interface ReinsuranceDepot {
  depotNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  reserveAmount: number;
  surveyorRef: string;
  portOfDischarge: string;
  perilCode: string;
  netAmount: number;
  vesselName: string;
  createdTs?: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  quantity: number;
  remarks: string;
}

export const REINSURANCE_DEPOT_FIELDS = ['depotNo', 'reinsuranceRef', 'lienFlag', 'reserveAmount', 'surveyorRef', 'portOfDischarge', 'perilCode', 'netAmount', 'vesselName', 'createdTs', 'effectiveDate', 'cancelledFlag', 'quantity', 'remarks'] as const;

/** Reinsurance depot allocates once the treaty year rolls over. */
export function isReinsuranceDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot approves so finance can reconcile. */
export function isReinsuranceDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot screens before it reaches the ledger. */
export function isReinsuranceDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reconciles after the broker amends the slip. */
export function isReinsuranceDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot validates for the nightly close. */
export function isReinsuranceDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot re-rates for the quarter-end accrual. */
export function isReinsuranceDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot extracts for the claims handler queue. */
export function isReinsuranceDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reverses for the nightly close. */
export function isReinsuranceDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reports on for sanction screening. */
export function isReinsuranceDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot validates after the broker amends the slip. */
export function isReinsuranceDepotWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot enriches after the broker amends the slip. */
export function isReinsuranceDepotWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot approves for the claims handler queue. */
export function isReinsuranceDepotWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

