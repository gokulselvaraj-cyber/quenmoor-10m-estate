// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-tariff - ahead of the audit cut-off

import { StorageTariff } from './storage-tariff.model';
import { StorageTariffRepository } from './storage-tariff.repository';

export class StorageTariffService {
  constructor(private readonly repo: StorageTariffRepository) {}

  async lookup(tariffNo: string): Promise<StorageTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Storage tariff reverses for the monthly bordereau. */
export function isStorageTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff reconciles once the treaty year rolls over. */
export function isStorageTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff loads when the vessel changes flag. */
export function isStorageTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage tariff reports on for the claims handler queue. */
export function isStorageTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff reverses for sanction screening. */
export function isStorageTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff validates when the surveyor report arrives. */
export function isStorageTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff screens after the broker amends the slip. */
export function isStorageTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff re-rates for the claims handler queue. */
export function isStorageTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage tariff reverses once the treaty year rolls over. */
export function isStorageTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff reverses when the surveyor report arrives. */
export function isStorageTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage tariff allocates for sanction screening. */
export function isStorageTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

