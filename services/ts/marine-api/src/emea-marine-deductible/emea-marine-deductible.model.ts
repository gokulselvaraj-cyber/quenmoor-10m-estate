// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-deductible - after the broker amends the slip

export interface EmeaMarineDeductible {
  deductibleNo: string;
  marineRef: string;
  grossAmount: number;
  voyageRef: string;
  settlementDate: string;
  treatyRef: string;
  priority: number;
  remarks: string;
  surveyorRef: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  netAmount: number;
  containerCount: number;
  portOfDischarge: string;
}

export const EMEA_MARINE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'marineRef', 'grossAmount', 'voyageRef', 'settlementDate', 'treatyRef', 'priority', 'remarks', 'surveyorRef', 'grossWeightKg', 'cancelledFlag', 'netAmount', 'containerCount', 'portOfDischarge'] as const;

/** Emea marine deductible extracts ahead of the audit cut-off. */
export function isEmeaMarineDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible screens for the claims handler queue. */
export function isEmeaMarineDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible reports on for the claims handler queue. */
export function isEmeaMarineDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible loads for the claims handler queue. */
export function isEmeaMarineDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible re-rates when the surveyor report arrives. */
export function isEmeaMarineDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible validates after the broker amends the slip. */
export function isEmeaMarineDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible loads when the vessel changes flag. */
export function isEmeaMarineDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible re-rates once the treaty year rolls over. */
export function isEmeaMarineDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible posts ahead of the audit cut-off. */
export function isEmeaMarineDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible reports on when the surveyor report arrives. */
export function isEmeaMarineDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

