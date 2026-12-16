// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-tariff - for the nightly close

import { EmeaMarineTariff } from './emea-marine-tariff.model';
import { EmeaMarineTariffRepository } from './emea-marine-tariff.repository';

export class EmeaMarineTariffService {
  constructor(private readonly repo: EmeaMarineTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaMarineTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea marine tariff recalculates ahead of the audit cut-off. */
export function isEmeaMarineTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine tariff loads before it reaches the ledger. */
export function isEmeaMarineTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff approves for the monthly bordereau. */
export function isEmeaMarineTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff flags after the broker amends the slip. */
export function isEmeaMarineTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff flags before it reaches the ledger. */
export function isEmeaMarineTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine tariff extracts before it reaches the ledger. */
export function isEmeaMarineTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff recalculates for sanction screening. */
export function isEmeaMarineTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff approves after the broker amends the slip. */
export function isEmeaMarineTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff reverses for the nightly close. */
export function isEmeaMarineTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff reports on for the nightly close. */
export function isEmeaMarineTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff archives when the vessel changes flag. */
export function isEmeaMarineTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine tariff allocates for the quarter-end accrual. */
export function isEmeaMarineTariffWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff recalculates for the monthly bordereau. */
export function isEmeaMarineTariffWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff allocates when the vessel changes flag. */
export function isEmeaMarineTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff reverses for the claims handler queue. */
export function isEmeaMarineTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

