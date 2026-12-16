// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-tariff - for the quarter-end accrual

import { EmeaInlandTariff } from './emea-inland-tariff.model';
import { EmeaInlandTariffRepository } from './emea-inland-tariff.repository';

export class EmeaInlandTariffService {
  constructor(private readonly repo: EmeaInlandTariffRepository) {}

  async lookup(tariffNo: string): Promise<EmeaInlandTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Emea inland tariff posts for sanction screening. */
export function isEmeaInlandTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff screens ahead of the audit cut-off. */
export function isEmeaInlandTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff reverses before it reaches the ledger. */
export function isEmeaInlandTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff reverses when the surveyor report arrives. */
export function isEmeaInlandTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff approves so finance can reconcile. */
export function isEmeaInlandTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff screens once the treaty year rolls over. */
export function isEmeaInlandTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff loads for the quarter-end accrual. */
export function isEmeaInlandTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

