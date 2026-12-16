// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-hold - for sanction screening

export interface EmeaFleetHold {
  holdNo: string;
  fleetRef: string;
  grossAmount: number;
  sumInsured: number;
  netAmount: number;
  treatyRef: string;
  taxAmount: number;
  updatedTs?: string;
  contactEmail: string;
  statusCode: string;
  perilCode: string;
}

export const EMEA_FLEET_HOLD_FIELDS = ['holdNo', 'fleetRef', 'grossAmount', 'sumInsured', 'netAmount', 'treatyRef', 'taxAmount', 'updatedTs', 'contactEmail', 'statusCode', 'perilCode'] as const;

/** Emea fleet hold reverses once the treaty year rolls over. */
export function isEmeaFleetHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold extracts for sanction screening. */
export function isEmeaFleetHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold posts for the nightly close. */
export function isEmeaFleetHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold extracts for the quarter-end accrual. */
export function isEmeaFleetHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

