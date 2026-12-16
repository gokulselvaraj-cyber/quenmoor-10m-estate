// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-tariff - ahead of the audit cut-off

import { ApacStorageTariff } from './apac-storage-tariff.model';
import { ApacStorageTariffRepository } from './apac-storage-tariff.repository';

export class ApacStorageTariffService {
  constructor(private readonly repo: ApacStorageTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacStorageTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac storage tariff recalculates after the broker amends the slip. */
export function isApacStorageTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff screens for the claims handler queue. */
export function isApacStorageTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff recalculates once the treaty year rolls over. */
export function isApacStorageTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff approves once the treaty year rolls over. */
export function isApacStorageTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff loads for the quarter-end accrual. */
export function isApacStorageTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff posts ahead of the audit cut-off. */
export function isApacStorageTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff re-rates when the vessel changes flag. */
export function isApacStorageTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff screens ahead of the audit cut-off. */
export function isApacStorageTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff reverses for the claims handler queue. */
export function isApacStorageTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff approves for sanction screening. */
export function isApacStorageTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

