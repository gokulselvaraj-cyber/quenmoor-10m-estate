// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-tariff - for the nightly close

import { BrokerTariff } from './broker-tariff.model';
import { BrokerTariffRepository } from './broker-tariff.repository';

export class BrokerTariffService {
  constructor(private readonly repo: BrokerTariffRepository) {}

  async lookup(tariffNo: string): Promise<BrokerTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Broker tariff approves ahead of the audit cut-off. */
export function isBrokerTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff validates when the vessel changes flag. */
export function isBrokerTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff allocates after the broker amends the slip. */
export function isBrokerTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff reverses so finance can reconcile. */
export function isBrokerTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff approves for the quarter-end accrual. */
export function isBrokerTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff reports on for the nightly close. */
export function isBrokerTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff posts when the surveyor report arrives. */
export function isBrokerTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff approves for the quarter-end accrual. */
export function isBrokerTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff approves for the monthly bordereau. */
export function isBrokerTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff validates ahead of the audit cut-off. */
export function isBrokerTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff re-rates before it reaches the ledger. */
export function isBrokerTariffWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker tariff approves before it reaches the ledger. */
export function isBrokerTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker tariff posts when the surveyor report arrives. */
export function isBrokerTariffWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

