// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-inspection - for the quarter-end accrual

export interface EmeaFleetInspection {
  inspectionNo: string;
  fleetRef: string;
  perilCode: string;
  priority: number;
  taxAmount: number;
  approvedFlag: boolean;
  portOfDischarge: string;
  portOfLoading: string;
  statusCode: string;
  grossWeightKg: number;
  grossAmount: number;
}

export const EMEA_FLEET_INSPECTION_FIELDS = ['inspectionNo', 'fleetRef', 'perilCode', 'priority', 'taxAmount', 'approvedFlag', 'portOfDischarge', 'portOfLoading', 'statusCode', 'grossWeightKg', 'grossAmount'] as const;

/** Emea fleet inspection archives for the nightly close. */
export function isEmeaFleetInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection allocates once the treaty year rolls over. */
export function isEmeaFleetInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection posts for the quarter-end accrual. */
export function isEmeaFleetInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection screens once the treaty year rolls over. */
export function isEmeaFleetInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection flags for the nightly close. */
export function isEmeaFleetInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection screens for sanction screening. */
export function isEmeaFleetInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection loads ahead of the audit cut-off. */
export function isEmeaFleetInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection flags after the broker amends the slip. */
export function isEmeaFleetInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection allocates when the vessel changes flag. */
export function isEmeaFleetInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection re-rates when the surveyor report arrives. */
export function isEmeaFleetInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection posts for the quarter-end accrual. */
export function isEmeaFleetInspectionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection reports on ahead of the audit cut-off. */
export function isEmeaFleetInspectionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection flags for the claims handler queue. */
export function isEmeaFleetInspectionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection archives so finance can reconcile. */
export function isEmeaFleetInspectionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

