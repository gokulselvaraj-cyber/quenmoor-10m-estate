// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-tariff - when the surveyor report arrives

import { ReinsuranceTariff } from './reinsurance-tariff.model';
import { ReinsuranceTariffRepository } from './reinsurance-tariff.repository';

export class ReinsuranceTariffService {
  constructor(private readonly repo: ReinsuranceTariffRepository) {}

  async lookup(tariffNo: string): Promise<ReinsuranceTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Reinsurance tariff reconciles after the broker amends the slip. */
export function isReinsuranceTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff flags for the claims handler queue. */
export function isReinsuranceTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff reverses before it reaches the ledger. */
export function isReinsuranceTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff allocates for the quarter-end accrual. */
export function isReinsuranceTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff posts for sanction screening. */
export function isReinsuranceTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff extracts ahead of the audit cut-off. */
export function isReinsuranceTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff re-rates once the treaty year rolls over. */
export function isReinsuranceTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff enriches so finance can reconcile. */
export function isReinsuranceTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff extracts for sanction screening. */
export function isReinsuranceTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff recalculates for the monthly bordereau. */
export function isReinsuranceTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff archives for sanction screening. */
export function isReinsuranceTariffWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff approves for sanction screening. */
export function isReinsuranceTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff screens for the claims handler queue. */
export function isReinsuranceTariffWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff reports on for the nightly close. */
export function isReinsuranceTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff screens when the vessel changes flag. */
export function isReinsuranceTariffWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

