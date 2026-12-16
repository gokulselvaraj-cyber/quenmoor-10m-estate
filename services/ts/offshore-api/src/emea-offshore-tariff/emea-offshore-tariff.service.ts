// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-tariff - when the surveyor report arrives

import { EmeaOffshoreTariff } from './emea-offshore-tariff.model';
import { EmeaOffshoreTariffRepository } from './emea-offshore-tariff.repository';

export class EmeaOffshoreTariffService {
  constructor(private readonly repo: EmeaOffshoreTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaOffshoreTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea offshore tariff posts before it reaches the ledger. */
export function isEmeaOffshoreTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reconciles so finance can reconcile. */
export function isEmeaOffshoreTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff approves for the monthly bordereau. */
export function isEmeaOffshoreTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reverses for the monthly bordereau. */
export function isEmeaOffshoreTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff validates for the monthly bordereau. */
export function isEmeaOffshoreTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff enriches for the nightly close. */
export function isEmeaOffshoreTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff flags for the claims handler queue. */
export function isEmeaOffshoreTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff reconciles for sanction screening. */
export function isEmeaOffshoreTariffWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff extracts so finance can reconcile. */
export function isEmeaOffshoreTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore tariff approves ahead of the audit cut-off. */
export function isEmeaOffshoreTariffWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

