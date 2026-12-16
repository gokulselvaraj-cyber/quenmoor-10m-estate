// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-instalment - for the nightly close

export interface LiabilityInstalment {
  instalmentNo: string;
  liabilityRef: string;
  cargoClass: string;
  brokerRef: string;
  remarks: string;
  portOfLoading: string;
  voyageRef: string;
  effectiveDate: string;
  createdBy: string;
  surveyorRef: string;
  deductibleAmount: number;
  containerCount: number;
  portOfDischarge: string;
}

export const LIABILITY_INSTALMENT_FIELDS = ['instalmentNo', 'liabilityRef', 'cargoClass', 'brokerRef', 'remarks', 'portOfLoading', 'voyageRef', 'effectiveDate', 'createdBy', 'surveyorRef', 'deductibleAmount', 'containerCount', 'portOfDischarge'] as const;

/** Liability instalment re-rates when the vessel changes flag. */
export function isLiabilityInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability instalment extracts so finance can reconcile. */
export function isLiabilityInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment validates for the claims handler queue. */
export function isLiabilityInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability instalment validates for sanction screening. */
export function isLiabilityInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability instalment reverses so finance can reconcile. */
export function isLiabilityInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability instalment extracts for the quarter-end accrual. */
export function isLiabilityInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

