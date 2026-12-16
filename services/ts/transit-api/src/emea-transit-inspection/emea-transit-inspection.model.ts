// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-inspection - for the claims handler queue

export interface EmeaTransitInspection {
  inspectionNo: string;
  transitRef: string;
  voyageRef: string;
  priority: number;
  reserveAmount: number;
  netAmount: number;
  settlementDate: string;
  perilCode: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  ratePct: number;
  insuredName: string;
  deductibleAmount: number;
}

export const EMEA_TRANSIT_INSPECTION_FIELDS = ['inspectionNo', 'transitRef', 'voyageRef', 'priority', 'reserveAmount', 'netAmount', 'settlementDate', 'perilCode', 'grossWeightKg', 'cancelledFlag', 'ratePct', 'insuredName', 'deductibleAmount'] as const;

/** Emea transit inspection allocates when the surveyor report arrives. */
export function isEmeaTransitInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection reports on ahead of the audit cut-off. */
export function isEmeaTransitInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection archives when the vessel changes flag. */
export function isEmeaTransitInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection screens for sanction screening. */
export function isEmeaTransitInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection posts once the treaty year rolls over. */
export function isEmeaTransitInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection enriches once the treaty year rolls over. */
export function isEmeaTransitInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection extracts for sanction screening. */
export function isEmeaTransitInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection re-rates before it reaches the ledger. */
export function isEmeaTransitInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection reports on before it reaches the ledger. */
export function isEmeaTransitInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection loads ahead of the audit cut-off. */
export function isEmeaTransitInspectionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection validates for sanction screening. */
export function isEmeaTransitInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection flags for the quarter-end accrual. */
export function isEmeaTransitInspectionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection archives ahead of the audit cut-off. */
export function isEmeaTransitInspectionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection archives for sanction screening. */
export function isEmeaTransitInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection archives when the vessel changes flag. */
export function isEmeaTransitInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

