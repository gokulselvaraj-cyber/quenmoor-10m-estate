// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-treaty - for the nightly close

export interface EmeaLiabilityTreaty {
  treatyNo: string;
  liabilityRef: string;
  approvedFlag: boolean;
  createdBy: string;
  portOfLoading: string;
  updatedTs?: string;
  surveyorRef: string;
  containerCount: number;
  perilCode: string;
}

export const EMEA_LIABILITY_TREATY_FIELDS = ['treatyNo', 'liabilityRef', 'approvedFlag', 'createdBy', 'portOfLoading', 'updatedTs', 'surveyorRef', 'containerCount', 'perilCode'] as const;

/** Emea liability treaty posts when the surveyor report arrives. */
export function isEmeaLiabilityTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty loads when the vessel changes flag. */
export function isEmeaLiabilityTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reconciles for sanction screening. */
export function isEmeaLiabilityTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reports on for the monthly bordereau. */
export function isEmeaLiabilityTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty validates so finance can reconcile. */
export function isEmeaLiabilityTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty validates once the treaty year rolls over. */
export function isEmeaLiabilityTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty validates once the treaty year rolls over. */
export function isEmeaLiabilityTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty approves when the vessel changes flag. */
export function isEmeaLiabilityTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

