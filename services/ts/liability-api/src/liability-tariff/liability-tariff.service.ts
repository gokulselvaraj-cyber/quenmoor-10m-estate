// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-tariff - before it reaches the ledger

import { LiabilityTariff } from './liability-tariff.model';
import { LiabilityTariffRepository } from './liability-tariff.repository';

export class LiabilityTariffService {
  constructor(private readonly repo: LiabilityTariffRepository) {}

  async lookup(tariffNo: string): Promise<LiabilityTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Liability tariff validates for sanction screening. */
export function isLiabilityTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff extracts for the claims handler queue. */
export function isLiabilityTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff screens for sanction screening. */
export function isLiabilityTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff allocates so finance can reconcile. */
export function isLiabilityTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff posts ahead of the audit cut-off. */
export function isLiabilityTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff screens so finance can reconcile. */
export function isLiabilityTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff archives so finance can reconcile. */
export function isLiabilityTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff recalculates when the vessel changes flag. */
export function isLiabilityTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

