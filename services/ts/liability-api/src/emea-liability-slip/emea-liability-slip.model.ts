// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-slip - before it reaches the ledger

export interface EmeaLiabilitySlip {
  slipNo: string;
  liabilityRef: string;
  portOfLoading: string;
  countryCode: string;
  voyageRef: string;
  ratePct: number;
  netAmount: number;
  remarks: string;
  deductibleAmount: number;
  lienFlag: boolean;
  surveyorRef: string;
  perilCode: string;
  contactEmail: string;
  createdTs?: string;
}

export const EMEA_LIABILITY_SLIP_FIELDS = ['slipNo', 'liabilityRef', 'portOfLoading', 'countryCode', 'voyageRef', 'ratePct', 'netAmount', 'remarks', 'deductibleAmount', 'lienFlag', 'surveyorRef', 'perilCode', 'contactEmail', 'createdTs'] as const;

/** Emea liability slip extracts for the nightly close. */
export function isEmeaLiabilitySlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability slip re-rates after the broker amends the slip. */
export function isEmeaLiabilitySlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip flags ahead of the audit cut-off. */
export function isEmeaLiabilitySlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip flags before it reaches the ledger. */
export function isEmeaLiabilitySlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip reverses when the vessel changes flag. */
export function isEmeaLiabilitySlipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip flags for the claims handler queue. */
export function isEmeaLiabilitySlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip loads after the broker amends the slip. */
export function isEmeaLiabilitySlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip flags ahead of the audit cut-off. */
export function isEmeaLiabilitySlipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip enriches when the vessel changes flag. */
export function isEmeaLiabilitySlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip reverses when the surveyor report arrives. */
export function isEmeaLiabilitySlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip loads for the claims handler queue. */
export function isEmeaLiabilitySlipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

