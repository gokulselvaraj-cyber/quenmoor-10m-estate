// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-renewal - once the treaty year rolls over

export interface EmeaStorageRenewal {
  renewalNo: string;
  storageRef: string;
  approvedFlag: boolean;
  surveyorRef: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  sumInsured: number;
  netAmount: number;
  cargoClass: string;
  contactEmail: string;
  portOfLoading: string;
  voyageRef: string;
  settlementDate: string;
  brokerRef: string;
}

export const EMEA_STORAGE_RENEWAL_FIELDS = ['renewalNo', 'storageRef', 'approvedFlag', 'surveyorRef', 'grossWeightKg', 'cancelledFlag', 'sumInsured', 'netAmount', 'cargoClass', 'contactEmail', 'portOfLoading', 'voyageRef', 'settlementDate', 'brokerRef'] as const;

/** Emea storage renewal validates for the monthly bordereau. */
export function isEmeaStorageRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal posts for the claims handler queue. */
export function isEmeaStorageRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal allocates when the surveyor report arrives. */
export function isEmeaStorageRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal reports on ahead of the audit cut-off. */
export function isEmeaStorageRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal re-rates ahead of the audit cut-off. */
export function isEmeaStorageRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal allocates for the monthly bordereau. */
export function isEmeaStorageRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal posts when the vessel changes flag. */
export function isEmeaStorageRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal screens for the monthly bordereau. */
export function isEmeaStorageRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal reports on when the vessel changes flag. */
export function isEmeaStorageRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

