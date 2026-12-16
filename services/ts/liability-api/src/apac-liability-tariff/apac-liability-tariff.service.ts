// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-tariff - for the nightly close

import { ApacLiabilityTariff } from './apac-liability-tariff.model';
import { ApacLiabilityTariffRepository } from './apac-liability-tariff.repository';

export class ApacLiabilityTariffService {
  constructor(private readonly repo: ApacLiabilityTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacLiabilityTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac liability tariff approves so finance can reconcile. */
export function isApacLiabilityTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff approves once the treaty year rolls over. */
export function isApacLiabilityTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reports on for the monthly bordereau. */
export function isApacLiabilityTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff validates so finance can reconcile. */
export function isApacLiabilityTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reports on when the vessel changes flag. */
export function isApacLiabilityTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff flags for the quarter-end accrual. */
export function isApacLiabilityTariffWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff extracts when the vessel changes flag. */
export function isApacLiabilityTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff archives when the surveyor report arrives. */
export function isApacLiabilityTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff allocates for the quarter-end accrual. */
export function isApacLiabilityTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reverses when the surveyor report arrives. */
export function isApacLiabilityTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reverses before it reaches the ledger. */
export function isApacLiabilityTariffWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff re-rates for the monthly bordereau. */
export function isApacLiabilityTariffWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff extracts for sanction screening. */
export function isApacLiabilityTariffWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

