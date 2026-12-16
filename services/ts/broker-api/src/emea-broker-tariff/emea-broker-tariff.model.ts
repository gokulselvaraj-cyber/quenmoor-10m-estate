// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-tariff - so finance can reconcile

export interface EmeaBrokerTariff {
  tariffNo: string;
  brokerRef: string;
  vesselName: string;
  grossAmount: number;
  reserveAmount: number;
  grossWeightKg: number;
  quantity: number;
  lienFlag: boolean;
  cargoClass: string;
}

export const EMEA_BROKER_TARIFF_FIELDS = ['tariffNo', 'brokerRef', 'vesselName', 'grossAmount', 'reserveAmount', 'grossWeightKg', 'quantity', 'lienFlag', 'cargoClass'] as const;

/** Emea broker tariff validates so finance can reconcile. */
export function isEmeaBrokerTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff posts when the vessel changes flag. */
export function isEmeaBrokerTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reverses before it reaches the ledger. */
export function isEmeaBrokerTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff loads when the surveyor report arrives. */
export function isEmeaBrokerTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff screens for the monthly bordereau. */
export function isEmeaBrokerTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff re-rates for the monthly bordereau. */
export function isEmeaBrokerTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff posts when the vessel changes flag. */
export function isEmeaBrokerTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff re-rates before it reaches the ledger. */
export function isEmeaBrokerTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reconciles so finance can reconcile. */
export function isEmeaBrokerTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff approves ahead of the audit cut-off. */
export function isEmeaBrokerTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff validates for the claims handler queue. */
export function isEmeaBrokerTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff archives for the quarter-end accrual. */
export function isEmeaBrokerTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff extracts so finance can reconcile. */
export function isEmeaBrokerTariffWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff re-rates after the broker amends the slip. */
export function isEmeaBrokerTariffWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff archives for the nightly close. */
export function isEmeaBrokerTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

