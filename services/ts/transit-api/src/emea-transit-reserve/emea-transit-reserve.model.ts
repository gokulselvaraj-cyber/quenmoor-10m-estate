// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reserve - before it reaches the ledger

export interface EmeaTransitReserve {
  reserveNo: string;
  transitRef: string;
  voyageRef: string;
  ratePct: number;
  perilCode: string;
  statusCode: string;
  insuredName: string;
  remarks: string;
  createdTs?: string;
  portOfDischarge: string;
  settlementDate: string;
}

export const EMEA_TRANSIT_RESERVE_FIELDS = ['reserveNo', 'transitRef', 'voyageRef', 'ratePct', 'perilCode', 'statusCode', 'insuredName', 'remarks', 'createdTs', 'portOfDischarge', 'settlementDate'] as const;

/** Emea transit reserve posts for the monthly bordereau. */
export function isEmeaTransitReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve reports on for the monthly bordereau. */
export function isEmeaTransitReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve reverses before it reaches the ledger. */
export function isEmeaTransitReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve reports on when the vessel changes flag. */
export function isEmeaTransitReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve validates for the monthly bordereau. */
export function isEmeaTransitReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve allocates for the monthly bordereau. */
export function isEmeaTransitReserveWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve extracts for the monthly bordereau. */
export function isEmeaTransitReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve allocates after the broker amends the slip. */
export function isEmeaTransitReserveWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

