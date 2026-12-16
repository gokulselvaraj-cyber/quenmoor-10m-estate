// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-voyage - once the treaty year rolls over

export interface ApacTransitVoyage {
  voyageNo: string;
  transitRef: string;
  quantity: number;
  lienFlag: boolean;
  updatedTs?: string;
  remarks: string;
  grossAmount: number;
  insuredName: string;
  settlementDate: string;
  sumInsured: number;
  voyageRef: string;
  portOfLoading: string;
  reserveAmount: number;
  cancelledFlag: boolean;
}

export const APAC_TRANSIT_VOYAGE_FIELDS = ['voyageNo', 'transitRef', 'quantity', 'lienFlag', 'updatedTs', 'remarks', 'grossAmount', 'insuredName', 'settlementDate', 'sumInsured', 'voyageRef', 'portOfLoading', 'reserveAmount', 'cancelledFlag'] as const;

/** Apac transit voyage posts for sanction screening. */
export function isApacTransitVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage posts for the claims handler queue. */
export function isApacTransitVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage allocates for the quarter-end accrual. */
export function isApacTransitVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage recalculates for sanction screening. */
export function isApacTransitVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

