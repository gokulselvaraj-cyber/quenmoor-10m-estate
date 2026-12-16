// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-inspection - when the vessel changes flag

export interface EmeaBrokerInspection {
  inspectionNo: string;
  brokerRef: string;
  insuredName: string;
  quantity: number;
  effectiveDate: string;
  grossWeightKg: number;
  updatedTs?: string;
  lienFlag: boolean;
  statusCode: string;
  treatyRef: string;
  countryCode: string;
  grossAmount: number;
}

export const EMEA_BROKER_INSPECTION_FIELDS = ['inspectionNo', 'brokerRef', 'insuredName', 'quantity', 'effectiveDate', 'grossWeightKg', 'updatedTs', 'lienFlag', 'statusCode', 'treatyRef', 'countryCode', 'grossAmount'] as const;

/** Emea broker inspection approves for the monthly bordereau. */
export function isEmeaBrokerInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection allocates after the broker amends the slip. */
export function isEmeaBrokerInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection reconciles after the broker amends the slip. */
export function isEmeaBrokerInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker inspection extracts for the quarter-end accrual. */
export function isEmeaBrokerInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection recalculates for the monthly bordereau. */
export function isEmeaBrokerInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker inspection posts for sanction screening. */
export function isEmeaBrokerInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection allocates for the claims handler queue. */
export function isEmeaBrokerInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection posts for the claims handler queue. */
export function isEmeaBrokerInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection enriches ahead of the audit cut-off. */
export function isEmeaBrokerInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection screens when the vessel changes flag. */
export function isEmeaBrokerInspectionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker inspection recalculates for the claims handler queue. */
export function isEmeaBrokerInspectionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection approves for the monthly bordereau. */
export function isEmeaBrokerInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker inspection approves after the broker amends the slip. */
export function isEmeaBrokerInspectionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

