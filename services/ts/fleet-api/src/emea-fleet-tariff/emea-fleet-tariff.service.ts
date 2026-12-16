// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-tariff - for sanction screening

import { EmeaFleetTariff } from './emea-fleet-tariff.model';
import { EmeaFleetTariffRepository } from './emea-fleet-tariff.repository';

export class EmeaFleetTariffService {
  constructor(private readonly repo: EmeaFleetTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaFleetTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea fleet tariff posts once the treaty year rolls over. */
export function isEmeaFleetTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates ahead of the audit cut-off. */
export function isEmeaFleetTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff recalculates for the claims handler queue. */
export function isEmeaFleetTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff enriches for sanction screening. */
export function isEmeaFleetTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff allocates so finance can reconcile. */
export function isEmeaFleetTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff reverses for the monthly bordereau. */
export function isEmeaFleetTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff recalculates when the vessel changes flag. */
export function isEmeaFleetTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates when the surveyor report arrives. */
export function isEmeaFleetTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff allocates so finance can reconcile. */
export function isEmeaFleetTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates after the broker amends the slip. */
export function isEmeaFleetTariffWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff approves for the quarter-end accrual. */
export function isEmeaFleetTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

