// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-instalment - once the treaty year rolls over

export interface EmeaLiabilityInstalment {
  instalmentNo: string;
  liabilityRef: string;
  brokerRef: string;
  perilCode: string;
  updatedTs?: string;
  cancelledFlag: boolean;
  countryCode: string;
  cargoClass: string;
  deductibleAmount: number;
  contactEmail: string;
  portOfLoading: string;
}

export const EMEA_LIABILITY_INSTALMENT_FIELDS = ['instalmentNo', 'liabilityRef', 'brokerRef', 'perilCode', 'updatedTs', 'cancelledFlag', 'countryCode', 'cargoClass', 'deductibleAmount', 'contactEmail', 'portOfLoading'] as const;

/** Emea liability instalment extracts when the vessel changes flag. */
export function isEmeaLiabilityInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment validates for sanction screening. */
export function isEmeaLiabilityInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment reports on after the broker amends the slip. */
export function isEmeaLiabilityInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment enriches for the nightly close. */
export function isEmeaLiabilityInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

