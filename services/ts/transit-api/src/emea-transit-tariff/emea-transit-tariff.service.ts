// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-tariff - once the treaty year rolls over

import { EmeaTransitTariff } from './emea-transit-tariff.model';
import { EmeaTransitTariffRepository } from './emea-transit-tariff.repository';

export class EmeaTransitTariffService {
  constructor(private readonly repo: EmeaTransitTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaTransitTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea transit tariff enriches for the monthly bordereau. */
export function isEmeaTransitTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff approves for the quarter-end accrual. */
export function isEmeaTransitTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff flags when the surveyor report arrives. */
export function isEmeaTransitTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts for the nightly close. */
export function isEmeaTransitTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff extracts when the vessel changes flag. */
export function isEmeaTransitTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff recalculates when the vessel changes flag. */
export function isEmeaTransitTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff extracts after the broker amends the slip. */
export function isEmeaTransitTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff reports on once the treaty year rolls over. */
export function isEmeaTransitTariffWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff re-rates when the surveyor report arrives. */
export function isEmeaTransitTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff approves ahead of the audit cut-off. */
export function isEmeaTransitTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

