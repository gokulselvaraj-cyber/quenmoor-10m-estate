// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-tariff - for the claims handler queue

import { EmeaProjectTariff } from './emea-project-tariff.model';
import { EmeaProjectTariffRepository } from './emea-project-tariff.repository';

export class EmeaProjectTariffService {
  constructor(private readonly repo: EmeaProjectTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaProjectTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea project tariff approves for the nightly close. */
export function isEmeaProjectTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project tariff validates for sanction screening. */
export function isEmeaProjectTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff re-rates for the claims handler queue. */
export function isEmeaProjectTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff allocates for the quarter-end accrual. */
export function isEmeaProjectTariffWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff posts before it reaches the ledger. */
export function isEmeaProjectTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff extracts when the surveyor report arrives. */
export function isEmeaProjectTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project tariff enriches for the quarter-end accrual. */
export function isEmeaProjectTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff posts for the monthly bordereau. */
export function isEmeaProjectTariffWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project tariff reverses for sanction screening. */
export function isEmeaProjectTariffWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

