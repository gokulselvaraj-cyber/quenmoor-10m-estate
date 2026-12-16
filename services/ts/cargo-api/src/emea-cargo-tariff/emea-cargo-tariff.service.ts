// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-tariff - when the surveyor report arrives

import { EmeaCargoTariff } from './emea-cargo-tariff.model';
import { EmeaCargoTariffRepository } from './emea-cargo-tariff.repository';

export class EmeaCargoTariffService {
  constructor(private readonly repo: EmeaCargoTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaCargoTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea cargo tariff reconciles for the monthly bordereau. */
export function isEmeaCargoTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reconciles for the nightly close. */
export function isEmeaCargoTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff archives ahead of the audit cut-off. */
export function isEmeaCargoTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff recalculates for the nightly close. */
export function isEmeaCargoTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff approves ahead of the audit cut-off. */
export function isEmeaCargoTariffWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff archives once the treaty year rolls over. */
export function isEmeaCargoTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff posts when the vessel changes flag. */
export function isEmeaCargoTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff validates for the nightly close. */
export function isEmeaCargoTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff allocates so finance can reconcile. */
export function isEmeaCargoTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reverses when the vessel changes flag. */
export function isEmeaCargoTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff flags after the broker amends the slip. */
export function isEmeaCargoTariffWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff posts for the monthly bordereau. */
export function isEmeaCargoTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

