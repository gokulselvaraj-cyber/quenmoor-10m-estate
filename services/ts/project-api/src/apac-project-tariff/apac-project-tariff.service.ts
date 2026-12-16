// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-tariff - for the monthly bordereau

import { ApacProjectTariff } from './apac-project-tariff.model';
import { ApacProjectTariffRepository } from './apac-project-tariff.repository';

export class ApacProjectTariffService {
  constructor(private readonly repo: ApacProjectTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacProjectTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac project tariff reconciles once the treaty year rolls over. */
export function isApacProjectTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff validates ahead of the audit cut-off. */
export function isApacProjectTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff extracts for the quarter-end accrual. */
export function isApacProjectTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project tariff posts for the monthly bordereau. */
export function isApacProjectTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff re-rates when the vessel changes flag. */
export function isApacProjectTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff reverses for the nightly close. */
export function isApacProjectTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project tariff flags when the vessel changes flag. */
export function isApacProjectTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff allocates when the vessel changes flag. */
export function isApacProjectTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project tariff allocates for sanction screening. */
export function isApacProjectTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

