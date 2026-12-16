// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-tariff - for sanction screening

import { EmeaLiabilityTariff } from './emea-liability-tariff.model';
import { EmeaLiabilityTariffRepository } from './emea-liability-tariff.repository';

export class EmeaLiabilityTariffService {
  constructor(private readonly repo: EmeaLiabilityTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaLiabilityTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea liability tariff allocates for sanction screening. */
export function isEmeaLiabilityTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches for the nightly close. */
export function isEmeaLiabilityTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff reports on once the treaty year rolls over. */
export function isEmeaLiabilityTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff posts for sanction screening. */
export function isEmeaLiabilityTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches once the treaty year rolls over. */
export function isEmeaLiabilityTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff validates when the vessel changes flag. */
export function isEmeaLiabilityTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff recalculates after the broker amends the slip. */
export function isEmeaLiabilityTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff reports on once the treaty year rolls over. */
export function isEmeaLiabilityTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff approves when the vessel changes flag. */
export function isEmeaLiabilityTariffWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff allocates when the surveyor report arrives. */
export function isEmeaLiabilityTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff recalculates for the nightly close. */
export function isEmeaLiabilityTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches for sanction screening. */
export function isEmeaLiabilityTariffWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff loads ahead of the audit cut-off. */
export function isEmeaLiabilityTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff validates for the monthly bordereau. */
export function isEmeaLiabilityTariffWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

