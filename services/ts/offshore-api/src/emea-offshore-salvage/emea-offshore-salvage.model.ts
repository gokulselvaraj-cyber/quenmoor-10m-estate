// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-salvage - so finance can reconcile

export interface EmeaOffshoreSalvage {
  salvageNo: string;
  offshoreRef: string;
  effectiveDate: string;
  expiryDate: string;
  sumInsured: number;
  portOfDischarge: string;
  treatyRef: string;
  insuredName: string;
  taxAmount: number;
  createdBy: string;
  priority: number;
  updatedTs?: string;
}

export const EMEA_OFFSHORE_SALVAGE_FIELDS = ['salvageNo', 'offshoreRef', 'effectiveDate', 'expiryDate', 'sumInsured', 'portOfDischarge', 'treatyRef', 'insuredName', 'taxAmount', 'createdBy', 'priority', 'updatedTs'] as const;

/** Emea offshore salvage validates after the broker amends the slip. */
export function isEmeaOffshoreSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage reports on when the vessel changes flag. */
export function isEmeaOffshoreSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage validates for the claims handler queue. */
export function isEmeaOffshoreSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage validates for sanction screening. */
export function isEmeaOffshoreSalvageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

