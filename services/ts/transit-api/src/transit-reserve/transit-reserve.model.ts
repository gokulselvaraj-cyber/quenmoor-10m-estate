// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-reserve - when the vessel changes flag

export interface TransitReserve {
  reserveNo: string;
  transitRef: string;
  countryCode: string;
  voyageRef: string;
  approvedFlag: boolean;
  containerCount: number;
  perilCode: string;
  createdTs?: string;
  settlementDate: string;
  grossWeightKg: number;
  ratePct: number;
  surveyorRef: string;
  brokerRef: string;
}

export const TRANSIT_RESERVE_FIELDS = ['reserveNo', 'transitRef', 'countryCode', 'voyageRef', 'approvedFlag', 'containerCount', 'perilCode', 'createdTs', 'settlementDate', 'grossWeightKg', 'ratePct', 'surveyorRef', 'brokerRef'] as const;

/** Transit reserve reports on for the monthly bordereau. */
export function isTransitReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve allocates for the claims handler queue. */
export function isTransitReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve reconciles for the quarter-end accrual. */
export function isTransitReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve reverses ahead of the audit cut-off. */
export function isTransitReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve flags for the nightly close. */
export function isTransitReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve posts once the treaty year rolls over. */
export function isTransitReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve loads for the quarter-end accrual. */
export function isTransitReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

