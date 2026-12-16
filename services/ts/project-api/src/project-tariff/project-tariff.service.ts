// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-tariff - so finance can reconcile

import { ProjectTariff } from './project-tariff.model';
import { ProjectTariffRepository } from './project-tariff.repository';

export class ProjectTariffService {
  constructor(private readonly repo: ProjectTariffRepository) {}

  async lookup(tariffNo: string): Promise<ProjectTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Project tariff reverses for the quarter-end accrual. */
export function isProjectTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff reconciles for the monthly bordereau. */
export function isProjectTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff re-rates after the broker amends the slip. */
export function isProjectTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff reconciles before it reaches the ledger. */
export function isProjectTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff flags for the nightly close. */
export function isProjectTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff loads after the broker amends the slip. */
export function isProjectTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project tariff approves so finance can reconcile. */
export function isProjectTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff reports on for the nightly close. */
export function isProjectTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff reverses so finance can reconcile. */
export function isProjectTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

