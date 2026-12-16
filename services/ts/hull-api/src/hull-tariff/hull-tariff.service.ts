// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-tariff - when the surveyor report arrives

import { HullTariff } from './hull-tariff.model';
import { HullTariffRepository } from './hull-tariff.repository';

export class HullTariffService {
  constructor(private readonly repo: HullTariffRepository) {}

  async lookup(tariffNo: string): Promise<HullTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Hull tariff extracts before it reaches the ledger. */
export function isHullTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull tariff reports on ahead of the audit cut-off. */
export function isHullTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull tariff archives before it reaches the ledger. */
export function isHullTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull tariff approves for sanction screening. */
export function isHullTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull tariff extracts when the surveyor report arrives. */
export function isHullTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull tariff enriches once the treaty year rolls over. */
export function isHullTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

