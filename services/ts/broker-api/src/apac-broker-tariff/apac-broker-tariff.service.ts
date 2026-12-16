// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-tariff - before it reaches the ledger

import { ApacBrokerTariff } from './apac-broker-tariff.model';
import { ApacBrokerTariffRepository } from './apac-broker-tariff.repository';

export class ApacBrokerTariffService {
  constructor(private readonly repo: ApacBrokerTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacBrokerTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac broker tariff extracts for the monthly bordereau. */
export function isApacBrokerTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker tariff posts once the treaty year rolls over. */
export function isApacBrokerTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff extracts before it reaches the ledger. */
export function isApacBrokerTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff archives once the treaty year rolls over. */
export function isApacBrokerTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff extracts before it reaches the ledger. */
export function isApacBrokerTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff posts for the claims handler queue. */
export function isApacBrokerTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker tariff screens before it reaches the ledger. */
export function isApacBrokerTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff posts for sanction screening. */
export function isApacBrokerTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker tariff re-rates for the nightly close. */
export function isApacBrokerTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

