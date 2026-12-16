// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cession - once the treaty year rolls over

export interface EmeaFleetCession {
  cessionNo: string;
  fleetRef: string;
  surveyorRef: string;
  createdBy: string;
  reserveAmount: number;
  netAmount: number;
  createdTs?: string;
  sumInsured: number;
  treatyRef: string;
  cancelledFlag: boolean;
}

export const EMEA_FLEET_CESSION_FIELDS = ['cessionNo', 'fleetRef', 'surveyorRef', 'createdBy', 'reserveAmount', 'netAmount', 'createdTs', 'sumInsured', 'treatyRef', 'cancelledFlag'] as const;

/** Emea fleet cession validates before it reaches the ledger. */
export function isEmeaFleetCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cession re-rates once the treaty year rolls over. */
export function isEmeaFleetCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cession enriches when the surveyor report arrives. */
export function isEmeaFleetCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession reverses for the nightly close. */
export function isEmeaFleetCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

