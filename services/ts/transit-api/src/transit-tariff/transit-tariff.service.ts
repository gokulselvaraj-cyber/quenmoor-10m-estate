// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-tariff - for the monthly bordereau

import { TransitTariff } from './transit-tariff.model';
import { TransitTariffRepository } from './transit-tariff.repository';

export class TransitTariffService {
  constructor(private readonly repo: TransitTariffRepository) {}

  async lookup(tariffNo: string): Promise<TransitTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Transit tariff enriches after the broker amends the slip. */
export function isTransitTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit tariff loads when the vessel changes flag. */
export function isTransitTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit tariff allocates for the nightly close. */
export function isTransitTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff validates so finance can reconcile. */
export function isTransitTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit tariff approves for the nightly close. */
export function isTransitTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff screens once the treaty year rolls over. */
export function isTransitTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit tariff reports on for the nightly close. */
export function isTransitTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

