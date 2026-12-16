// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-tariff - when the surveyor report arrives

import { MarineTariff } from './marine-tariff.model';
import { MarineTariffRepository } from './marine-tariff.repository';

export class MarineTariffService {
  constructor(private readonly repo: MarineTariffRepository) {}

  async lookup(tariffNo: string): Promise<MarineTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Marine tariff validates for the claims handler queue. */
export function isMarineTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff recalculates for sanction screening. */
export function isMarineTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff validates once the treaty year rolls over. */
export function isMarineTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff archives when the vessel changes flag. */
export function isMarineTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff recalculates ahead of the audit cut-off. */
export function isMarineTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff reconciles when the vessel changes flag. */
export function isMarineTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff recalculates when the vessel changes flag. */
export function isMarineTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine tariff allocates for the claims handler queue. */
export function isMarineTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff reconciles after the broker amends the slip. */
export function isMarineTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff validates for the claims handler queue. */
export function isMarineTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff reverses for the claims handler queue. */
export function isMarineTariffWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

