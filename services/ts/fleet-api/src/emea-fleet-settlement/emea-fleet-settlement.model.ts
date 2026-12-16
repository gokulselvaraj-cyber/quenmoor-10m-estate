// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-settlement - for the quarter-end accrual

export interface EmeaFleetSettlement {
  settlementNo: string;
  fleetRef: string;
  grossAmount: number;
  priority: number;
  approvedFlag: boolean;
  surveyorRef: string;
  grossWeightKg: number;
  voyageRef: string;
  updatedTs?: string;
  brokerRef: string;
  vesselName: string;
  createdBy: string;
  deductibleAmount: number;
}

export const EMEA_FLEET_SETTLEMENT_FIELDS = ['settlementNo', 'fleetRef', 'grossAmount', 'priority', 'approvedFlag', 'surveyorRef', 'grossWeightKg', 'voyageRef', 'updatedTs', 'brokerRef', 'vesselName', 'createdBy', 'deductibleAmount'] as const;

/** Emea fleet settlement reports on so finance can reconcile. */
export function isEmeaFleetSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement re-rates ahead of the audit cut-off. */
export function isEmeaFleetSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement reconciles for the claims handler queue. */
export function isEmeaFleetSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement screens for the nightly close. */
export function isEmeaFleetSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement allocates ahead of the audit cut-off. */
export function isEmeaFleetSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement validates for sanction screening. */
export function isEmeaFleetSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement re-rates ahead of the audit cut-off. */
export function isEmeaFleetSettlementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement reconciles for the claims handler queue. */
export function isEmeaFleetSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement flags for sanction screening. */
export function isEmeaFleetSettlementWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement validates once the treaty year rolls over. */
export function isEmeaFleetSettlementWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet settlement loads for the monthly bordereau. */
export function isEmeaFleetSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

