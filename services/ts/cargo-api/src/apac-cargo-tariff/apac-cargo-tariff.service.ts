// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-tariff - for the nightly close

import { ApacCargoTariff } from './apac-cargo-tariff.model';
import { ApacCargoTariffRepository } from './apac-cargo-tariff.repository';

export class ApacCargoTariffService {
  constructor(private readonly repo: ApacCargoTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacCargoTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac cargo tariff recalculates for sanction screening. */
export function isApacCargoTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff allocates when the surveyor report arrives. */
export function isApacCargoTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff recalculates ahead of the audit cut-off. */
export function isApacCargoTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff recalculates when the vessel changes flag. */
export function isApacCargoTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff flags for the nightly close. */
export function isApacCargoTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff loads for the nightly close. */
export function isApacCargoTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

