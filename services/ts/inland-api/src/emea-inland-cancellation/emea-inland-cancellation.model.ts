// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cancellation - so finance can reconcile

export interface EmeaInlandCancellation {
  cancellationNo: string;
  inlandRef: string;
  netAmount: number;
  ratePct: number;
  updatedTs?: string;
  lienFlag: boolean;
  settlementDate: string;
  lineCount: number;
  sumInsured: number;
  createdTs?: string;
  remarks: string;
  perilCode: string;
  priority: number;
  insuredName: string;
}

export const EMEA_INLAND_CANCELLATION_FIELDS = ['cancellationNo', 'inlandRef', 'netAmount', 'ratePct', 'updatedTs', 'lienFlag', 'settlementDate', 'lineCount', 'sumInsured', 'createdTs', 'remarks', 'perilCode', 'priority', 'insuredName'] as const;

/** Emea inland cancellation posts once the treaty year rolls over. */
export function isEmeaInlandCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation loads when the surveyor report arrives. */
export function isEmeaInlandCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation flags before it reaches the ledger. */
export function isEmeaInlandCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation loads for the monthly bordereau. */
export function isEmeaInlandCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

