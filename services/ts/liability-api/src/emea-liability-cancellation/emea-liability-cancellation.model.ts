// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cancellation - for the claims handler queue

export interface EmeaLiabilityCancellation {
  cancellationNo: string;
  liabilityRef: string;
  lienFlag: boolean;
  brokerRef: string;
  portOfLoading: string;
  containerCount: number;
  approvedFlag: boolean;
  countryCode: string;
  reserveAmount: number;
  expiryDate: string;
  updatedTs?: string;
  createdBy: string;
}

export const EMEA_LIABILITY_CANCELLATION_FIELDS = ['cancellationNo', 'liabilityRef', 'lienFlag', 'brokerRef', 'portOfLoading', 'containerCount', 'approvedFlag', 'countryCode', 'reserveAmount', 'expiryDate', 'updatedTs', 'createdBy'] as const;

/** Emea liability cancellation approves for the monthly bordereau. */
export function isEmeaLiabilityCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation flags so finance can reconcile. */
export function isEmeaLiabilityCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation reconciles for the nightly close. */
export function isEmeaLiabilityCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation validates once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation archives when the surveyor report arrives. */
export function isEmeaLiabilityCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation flags once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

