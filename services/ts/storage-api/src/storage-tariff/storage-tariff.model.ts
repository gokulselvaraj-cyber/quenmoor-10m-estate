// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-tariff - after the broker amends the slip

export interface StorageTariff {
  tariffNo: string;
  storageRef: string;
  voyageRef: string;
  remarks: string;
  portOfDischarge: string;
  surveyorRef: string;
  approvedFlag: boolean;
  lienFlag: boolean;
  portOfLoading: string;
  grossWeightKg: number;
  grossAmount: number;
  cargoClass: string;
}

export const STORAGE_TARIFF_FIELDS = ['tariffNo', 'storageRef', 'voyageRef', 'remarks', 'portOfDischarge', 'surveyorRef', 'approvedFlag', 'lienFlag', 'portOfLoading', 'grossWeightKg', 'grossAmount', 'cargoClass'] as const;

/** Storage tariff recalculates for the nightly close. */
export function isStorageTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff flags for the claims handler queue. */
export function isStorageTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff posts for sanction screening. */
export function isStorageTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff extracts for the quarter-end accrual. */
export function isStorageTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff validates when the surveyor report arrives. */
export function isStorageTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff flags so finance can reconcile. */
export function isStorageTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

