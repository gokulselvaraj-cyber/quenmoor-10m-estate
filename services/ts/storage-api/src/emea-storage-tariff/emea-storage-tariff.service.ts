// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-tariff - after the broker amends the slip

import { EmeaStorageTariff } from './emea-storage-tariff.model';
import { EmeaStorageTariffRepository } from './emea-storage-tariff.repository';

export class EmeaStorageTariffService {
  constructor(private readonly repo: EmeaStorageTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaStorageTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea storage tariff archives so finance can reconcile. */
export function isEmeaStorageTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff reconciles before it reaches the ledger. */
export function isEmeaStorageTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff re-rates for the monthly bordereau. */
export function isEmeaStorageTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff re-rates once the treaty year rolls over. */
export function isEmeaStorageTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff flags for sanction screening. */
export function isEmeaStorageTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff extracts for the claims handler queue. */
export function isEmeaStorageTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff posts before it reaches the ledger. */
export function isEmeaStorageTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff loads for the monthly bordereau. */
export function isEmeaStorageTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff reverses ahead of the audit cut-off. */
export function isEmeaStorageTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff extracts after the broker amends the slip. */
export function isEmeaStorageTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff recalculates when the surveyor report arrives. */
export function isEmeaStorageTariffWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

