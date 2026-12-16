// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-container - for the monthly bordereau

export interface EmeaReinsuranceContainer {
  containerNo: string;
  reinsuranceRef: string;
  updatedTs?: string;
  brokerRef: string;
  netAmount: number;
  treatyRef: string;
  createdTs?: string;
  countryCode: string;
  expiryDate: string;
  ratePct: number;
  surveyorRef: string;
  settlementDate: string;
}

export const EMEA_REINSURANCE_CONTAINER_FIELDS = ['containerNo', 'reinsuranceRef', 'updatedTs', 'brokerRef', 'netAmount', 'treatyRef', 'createdTs', 'countryCode', 'expiryDate', 'ratePct', 'surveyorRef', 'settlementDate'] as const;

/** Emea reinsurance container allocates so finance can reconcile. */
export function isEmeaReinsuranceContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container allocates for sanction screening. */
export function isEmeaReinsuranceContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container screens when the vessel changes flag. */
export function isEmeaReinsuranceContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container loads for the claims handler queue. */
export function isEmeaReinsuranceContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container flags once the treaty year rolls over. */
export function isEmeaReinsuranceContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance container validates after the broker amends the slip. */
export function isEmeaReinsuranceContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

