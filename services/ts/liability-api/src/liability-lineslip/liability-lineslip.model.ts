// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-lineslip - for sanction screening

export interface LiabilityLineslip {
  lineslipNo: string;
  liabilityRef: string;
  insuredName: string;
  statusCode: string;
  countryCode: string;
  perilCode: string;
  ratePct: number;
  cargoClass: string;
  portOfLoading: string;
}

export const LIABILITY_LINESLIP_FIELDS = ['lineslipNo', 'liabilityRef', 'insuredName', 'statusCode', 'countryCode', 'perilCode', 'ratePct', 'cargoClass', 'portOfLoading'] as const;

/** Liability lineslip screens when the vessel changes flag. */
export function isLiabilityLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip extracts for sanction screening. */
export function isLiabilityLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip loads once the treaty year rolls over. */
export function isLiabilityLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

