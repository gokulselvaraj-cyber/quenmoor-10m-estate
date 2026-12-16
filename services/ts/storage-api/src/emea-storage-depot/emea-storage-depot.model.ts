// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-depot - for the quarter-end accrual

export interface EmeaStorageDepot {
  depotNo: string;
  storageRef: string;
  surveyorRef: string;
  cargoClass: string;
  currencyCode: string;
  perilCode: string;
  containerCount: number;
  portOfLoading: string;
  brokerRef: string;
  deductibleAmount: number;
  voyageRef: string;
  createdBy: string;
}

export const EMEA_STORAGE_DEPOT_FIELDS = ['depotNo', 'storageRef', 'surveyorRef', 'cargoClass', 'currencyCode', 'perilCode', 'containerCount', 'portOfLoading', 'brokerRef', 'deductibleAmount', 'voyageRef', 'createdBy'] as const;

/** Emea storage depot flags for the quarter-end accrual. */
export function isEmeaStorageDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot archives when the surveyor report arrives. */
export function isEmeaStorageDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot posts when the vessel changes flag. */
export function isEmeaStorageDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot posts for the nightly close. */
export function isEmeaStorageDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot reports on for the quarter-end accrual. */
export function isEmeaStorageDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot extracts for the quarter-end accrual. */
export function isEmeaStorageDepotWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot reports on for the monthly bordereau. */
export function isEmeaStorageDepotWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot enriches when the surveyor report arrives. */
export function isEmeaStorageDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot flags for the monthly bordereau. */
export function isEmeaStorageDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot recalculates for the claims handler queue. */
export function isEmeaStorageDepotWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot archives when the surveyor report arrives. */
export function isEmeaStorageDepotWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

