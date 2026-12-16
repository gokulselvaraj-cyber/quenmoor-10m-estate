// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-tariff - for the nightly close

import { EmeaBrokerTariff } from './emea-broker-tariff.model';
import { EmeaBrokerTariffRepository } from './emea-broker-tariff.repository';

export class EmeaBrokerTariffService {
  constructor(private readonly repo: EmeaBrokerTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaBrokerTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea broker tariff reconciles for the claims handler queue. */
export function isEmeaBrokerTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff approves for sanction screening. */
export function isEmeaBrokerTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff archives once the treaty year rolls over. */
export function isEmeaBrokerTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff re-rates for the quarter-end accrual. */
export function isEmeaBrokerTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff extracts for the nightly close. */
export function isEmeaBrokerTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff extracts ahead of the audit cut-off. */
export function isEmeaBrokerTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reconciles so finance can reconcile. */
export function isEmeaBrokerTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reconciles so finance can reconcile. */
export function isEmeaBrokerTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff posts for the quarter-end accrual. */
export function isEmeaBrokerTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff recalculates for sanction screening. */
export function isEmeaBrokerTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reverses ahead of the audit cut-off. */
export function isEmeaBrokerTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff recalculates so finance can reconcile. */
export function isEmeaBrokerTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

