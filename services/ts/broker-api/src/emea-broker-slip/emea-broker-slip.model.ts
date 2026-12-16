// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-slip - so finance can reconcile

export interface EmeaBrokerSlip {
  slipNo: string;
  brokerRef: string;
  expiryDate: string;
  perilCode: string;
  remarks: string;
  grossWeightKg: number;
  sumInsured: number;
  vesselName: string;
  cancelledFlag: boolean;
  cargoClass: string;
  netAmount: number;
  lienFlag: boolean;
}

export const EMEA_BROKER_SLIP_FIELDS = ['slipNo', 'brokerRef', 'expiryDate', 'perilCode', 'remarks', 'grossWeightKg', 'sumInsured', 'vesselName', 'cancelledFlag', 'cargoClass', 'netAmount', 'lienFlag'] as const;

/** Emea broker slip archives after the broker amends the slip. */
export function isEmeaBrokerSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip loads for the monthly bordereau. */
export function isEmeaBrokerSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip posts for the quarter-end accrual. */
export function isEmeaBrokerSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip approves for the claims handler queue. */
export function isEmeaBrokerSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip flags after the broker amends the slip. */
export function isEmeaBrokerSlipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip allocates for the quarter-end accrual. */
export function isEmeaBrokerSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip reconciles for the claims handler queue. */
export function isEmeaBrokerSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip posts ahead of the audit cut-off. */
export function isEmeaBrokerSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip reports on after the broker amends the slip. */
export function isEmeaBrokerSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip archives before it reaches the ledger. */
export function isEmeaBrokerSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip reconciles once the treaty year rolls over. */
export function isEmeaBrokerSlipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip loads when the surveyor report arrives. */
export function isEmeaBrokerSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip validates when the surveyor report arrives. */
export function isEmeaBrokerSlipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip loads for sanction screening. */
export function isEmeaBrokerSlipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

