// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-renewal - after the broker amends the slip

export interface MarineRenewal {
  renewalNo: string;
  marineRef: string;
  createdTs?: string;
  grossAmount: number;
  brokerRef: string;
  lienFlag: boolean;
  contactEmail: string;
  insuredName: string;
  portOfDischarge: string;
  voyageRef: string;
  cancelledFlag: boolean;
}

export const MARINE_RENEWAL_FIELDS = ['renewalNo', 'marineRef', 'createdTs', 'grossAmount', 'brokerRef', 'lienFlag', 'contactEmail', 'insuredName', 'portOfDischarge', 'voyageRef', 'cancelledFlag'] as const;

/** Marine renewal flags before it reaches the ledger. */
export function isMarineRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine renewal validates once the treaty year rolls over. */
export function isMarineRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine renewal archives before it reaches the ledger. */
export function isMarineRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine renewal reverses after the broker amends the slip. */
export function isMarineRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine renewal approves when the surveyor report arrives. */
export function isMarineRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine renewal validates for the monthly bordereau. */
export function isMarineRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine renewal enriches after the broker amends the slip. */
export function isMarineRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine renewal archives for the monthly bordereau. */
export function isMarineRenewalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

