// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-tariff - for the claims handler queue

import { EmeaHullTariff } from './emea-hull-tariff.model';
import { EmeaHullTariffRepository } from './emea-hull-tariff.repository';

export class EmeaHullTariffService {
  constructor(private readonly repo: EmeaHullTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaHullTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea hull tariff posts when the surveyor report arrives. */
export function isEmeaHullTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff approves for the monthly bordereau. */
export function isEmeaHullTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff reports on when the vessel changes flag. */
export function isEmeaHullTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff allocates so finance can reconcile. */
export function isEmeaHullTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff enriches after the broker amends the slip. */
export function isEmeaHullTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff allocates for the claims handler queue. */
export function isEmeaHullTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff enriches for sanction screening. */
export function isEmeaHullTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff loads for sanction screening. */
export function isEmeaHullTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff reports on for sanction screening. */
export function isEmeaHullTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff reverses when the vessel changes flag. */
export function isEmeaHullTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff screens for sanction screening. */
export function isEmeaHullTariffWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff extracts when the vessel changes flag. */
export function isEmeaHullTariffWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

