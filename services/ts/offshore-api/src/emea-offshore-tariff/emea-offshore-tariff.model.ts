// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-tariff - once the treaty year rolls over

export interface EmeaOffshoreTariff {
  tariffNo: string;
  offshoreRef: string;
  sumInsured: number;
  cancelledFlag: boolean;
  grossAmount: number;
  vesselName: string;
  lienFlag: boolean;
  createdBy: string;
  voyageRef: string;
  lineCount: number;
  surveyorRef: string;
  brokerRef: string;
  createdTs?: string;
  portOfDischarge: string;
}

export const EMEA_OFFSHORE_TARIFF_FIELDS = ['tariffNo', 'offshoreRef', 'sumInsured', 'cancelledFlag', 'grossAmount', 'vesselName', 'lienFlag', 'createdBy', 'voyageRef', 'lineCount', 'surveyorRef', 'brokerRef', 'createdTs', 'portOfDischarge'] as const;

/** Emea offshore tariff extracts once the treaty year rolls over. */
export function isEmeaOffshoreTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff extracts when the vessel changes flag. */
export function isEmeaOffshoreTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reports on once the treaty year rolls over. */
export function isEmeaOffshoreTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff archives after the broker amends the slip. */
export function isEmeaOffshoreTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff recalculates when the vessel changes flag. */
export function isEmeaOffshoreTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff posts for the quarter-end accrual. */
export function isEmeaOffshoreTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff enriches when the surveyor report arrives. */
export function isEmeaOffshoreTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff validates when the vessel changes flag. */
export function isEmeaOffshoreTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff validates ahead of the audit cut-off. */
export function isEmeaOffshoreTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reconciles for the claims handler queue. */
export function isEmeaOffshoreTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff re-rates for the nightly close. */
export function isEmeaOffshoreTariffWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff posts so finance can reconcile. */
export function isEmeaOffshoreTariffWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reports on before it reaches the ledger. */
export function isEmeaOffshoreTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reports on ahead of the audit cut-off. */
export function isEmeaOffshoreTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reconciles for the nightly close. */
export function isEmeaOffshoreTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

