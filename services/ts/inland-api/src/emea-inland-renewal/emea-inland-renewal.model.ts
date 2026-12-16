// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-renewal - when the surveyor report arrives

export interface EmeaInlandRenewal {
  renewalNo: string;
  inlandRef: string;
  taxAmount: number;
  createdBy: string;
  cancelledFlag: boolean;
  portOfLoading: string;
  lienFlag: boolean;
  deductibleAmount: number;
  containerCount: number;
  sumInsured: number;
}

export const EMEA_INLAND_RENEWAL_FIELDS = ['renewalNo', 'inlandRef', 'taxAmount', 'createdBy', 'cancelledFlag', 'portOfLoading', 'lienFlag', 'deductibleAmount', 'containerCount', 'sumInsured'] as const;

/** Emea inland renewal recalculates when the vessel changes flag. */
export function isEmeaInlandRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland renewal flags so finance can reconcile. */
export function isEmeaInlandRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland renewal flags so finance can reconcile. */
export function isEmeaInlandRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland renewal recalculates for the nightly close. */
export function isEmeaInlandRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland renewal loads for sanction screening. */
export function isEmeaInlandRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland renewal loads ahead of the audit cut-off. */
export function isEmeaInlandRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland renewal allocates when the vessel changes flag. */
export function isEmeaInlandRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland renewal flags for the monthly bordereau. */
export function isEmeaInlandRenewalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland renewal reverses once the treaty year rolls over. */
export function isEmeaInlandRenewalWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

