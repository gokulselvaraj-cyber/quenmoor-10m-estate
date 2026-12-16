// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-tariff - before it reaches the ledger

export interface BrokerTariff {
  tariffNo: string;
  brokerRef: string;
  reserveAmount: number;
  quantity: number;
  contactEmail: string;
  containerCount: number;
  portOfDischarge: string;
  createdTs?: string;
  cargoClass: string;
  priority: number;
}

export const BROKER_TARIFF_FIELDS = ['tariffNo', 'brokerRef', 'reserveAmount', 'quantity', 'contactEmail', 'containerCount', 'portOfDischarge', 'createdTs', 'cargoClass', 'priority'] as const;

/** Broker tariff re-rates when the vessel changes flag. */
export function isBrokerTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff reverses for the monthly bordereau. */
export function isBrokerTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff reconciles so finance can reconcile. */
export function isBrokerTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff archives so finance can reconcile. */
export function isBrokerTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff loads before it reaches the ledger. */
export function isBrokerTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff reports on for the nightly close. */
export function isBrokerTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff allocates when the surveyor report arrives. */
export function isBrokerTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff enriches before it reaches the ledger. */
export function isBrokerTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

