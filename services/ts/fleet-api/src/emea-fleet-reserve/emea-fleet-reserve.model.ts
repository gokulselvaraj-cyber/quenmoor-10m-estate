// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reserve - for the nightly close

export interface EmeaFleetReserve {
  reserveNo: string;
  fleetRef: string;
  createdBy: string;
  netAmount: number;
  settlementDate: string;
  brokerRef: string;
  remarks: string;
  surveyorRef: string;
  grossWeightKg: number;
  createdTs?: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  effectiveDate: string;
  insuredName: string;
}

export const EMEA_FLEET_RESERVE_FIELDS = ['reserveNo', 'fleetRef', 'createdBy', 'netAmount', 'settlementDate', 'brokerRef', 'remarks', 'surveyorRef', 'grossWeightKg', 'createdTs', 'reserveAmount', 'cancelledFlag', 'effectiveDate', 'insuredName'] as const;

/** Emea fleet reserve validates once the treaty year rolls over. */
export function isEmeaFleetReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve posts once the treaty year rolls over. */
export function isEmeaFleetReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve loads after the broker amends the slip. */
export function isEmeaFleetReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve recalculates ahead of the audit cut-off. */
export function isEmeaFleetReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve allocates after the broker amends the slip. */
export function isEmeaFleetReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve allocates for sanction screening. */
export function isEmeaFleetReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve reconciles for the monthly bordereau. */
export function isEmeaFleetReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

