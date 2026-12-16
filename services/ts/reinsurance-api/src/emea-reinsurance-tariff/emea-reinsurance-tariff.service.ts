// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-tariff - for the quarter-end accrual

import { EmeaReinsuranceTariff } from './emea-reinsurance-tariff.model';
import { EmeaReinsuranceTariffRepository } from './emea-reinsurance-tariff.repository';

export class EmeaReinsuranceTariffService {
  constructor(private readonly repo: EmeaReinsuranceTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaReinsuranceTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea reinsurance tariff approves ahead of the audit cut-off. */
export function isEmeaReinsuranceTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff reverses for the nightly close. */
export function isEmeaReinsuranceTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff screens when the vessel changes flag. */
export function isEmeaReinsuranceTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff reverses for sanction screening. */
export function isEmeaReinsuranceTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff enriches for the monthly bordereau. */
export function isEmeaReinsuranceTariffWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff reports on before it reaches the ledger. */
export function isEmeaReinsuranceTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

