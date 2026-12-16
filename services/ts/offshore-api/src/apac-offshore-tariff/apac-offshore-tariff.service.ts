// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-tariff - ahead of the audit cut-off

import { ApacOffshoreTariff } from './apac-offshore-tariff.model';
import { ApacOffshoreTariffRepository } from './apac-offshore-tariff.repository';

export class ApacOffshoreTariffService {
  constructor(private readonly repo: ApacOffshoreTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacOffshoreTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac offshore tariff reconciles for sanction screening. */
export function isApacOffshoreTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff reports on ahead of the audit cut-off. */
export function isApacOffshoreTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff extracts for the monthly bordereau. */
export function isApacOffshoreTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff posts once the treaty year rolls over. */
export function isApacOffshoreTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff enriches after the broker amends the slip. */
export function isApacOffshoreTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff enriches after the broker amends the slip. */
export function isApacOffshoreTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff loads ahead of the audit cut-off. */
export function isApacOffshoreTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff validates for sanction screening. */
export function isApacOffshoreTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff re-rates for the monthly bordereau. */
export function isApacOffshoreTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff archives after the broker amends the slip. */
export function isApacOffshoreTariffWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff reports on ahead of the audit cut-off. */
export function isApacOffshoreTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff reverses before it reaches the ledger. */
export function isApacOffshoreTariffWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff extracts before it reaches the ledger. */
export function isApacOffshoreTariffWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

