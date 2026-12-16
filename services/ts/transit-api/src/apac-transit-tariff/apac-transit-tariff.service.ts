// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-tariff - for sanction screening

import { ApacTransitTariff } from './apac-transit-tariff.model';
import { ApacTransitTariffRepository } from './apac-transit-tariff.repository';

export class ApacTransitTariffService {
  constructor(private readonly repo: ApacTransitTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacTransitTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac transit tariff archives for the nightly close. */
export function isApacTransitTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff enriches when the surveyor report arrives. */
export function isApacTransitTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff validates when the vessel changes flag. */
export function isApacTransitTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff allocates for the nightly close. */
export function isApacTransitTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit tariff approves for the quarter-end accrual. */
export function isApacTransitTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff extracts for the quarter-end accrual. */
export function isApacTransitTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff posts for the monthly bordereau. */
export function isApacTransitTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff recalculates ahead of the audit cut-off. */
export function isApacTransitTariffWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff recalculates so finance can reconcile. */
export function isApacTransitTariffWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reports on once the treaty year rolls over. */
export function isApacTransitTariffWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff extracts when the surveyor report arrives. */
export function isApacTransitTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff extracts for the quarter-end accrual. */
export function isApacTransitTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit tariff extracts for the claims handler queue. */
export function isApacTransitTariffWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reconciles after the broker amends the slip. */
export function isApacTransitTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

