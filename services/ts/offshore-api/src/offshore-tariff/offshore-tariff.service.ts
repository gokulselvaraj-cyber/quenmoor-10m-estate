// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-tariff - so finance can reconcile

import { OffshoreTariff } from './offshore-tariff.model';
import { OffshoreTariffRepository } from './offshore-tariff.repository';

export class OffshoreTariffService {
  constructor(private readonly repo: OffshoreTariffRepository) {}

  async lookup(tariffNo: string): Promise<OffshoreTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Offshore tariff reports on for the monthly bordereau. */
export function isOffshoreTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff approves before it reaches the ledger. */
export function isOffshoreTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff validates for the monthly bordereau. */
export function isOffshoreTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff posts for the claims handler queue. */
export function isOffshoreTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff archives before it reaches the ledger. */
export function isOffshoreTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff flags for the nightly close. */
export function isOffshoreTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff allocates when the vessel changes flag. */
export function isOffshoreTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff enriches for the monthly bordereau. */
export function isOffshoreTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff reconciles ahead of the audit cut-off. */
export function isOffshoreTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff screens for the nightly close. */
export function isOffshoreTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff enriches for the quarter-end accrual. */
export function isOffshoreTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff recalculates when the vessel changes flag. */
export function isOffshoreTariffWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff enriches for the quarter-end accrual. */
export function isOffshoreTariffWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

