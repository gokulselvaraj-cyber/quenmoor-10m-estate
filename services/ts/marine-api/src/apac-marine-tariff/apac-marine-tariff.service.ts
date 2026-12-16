// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-tariff - when the surveyor report arrives

import { ApacMarineTariff } from './apac-marine-tariff.model';
import { ApacMarineTariffRepository } from './apac-marine-tariff.repository';

export class ApacMarineTariffService {
  constructor(private readonly repo: ApacMarineTariffRepository) {}

  async lookup(tariffNo: string): Promise<ApacMarineTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Apac marine tariff posts so finance can reconcile. */
export function isApacMarineTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine tariff validates once the treaty year rolls over. */
export function isApacMarineTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff posts for the nightly close. */
export function isApacMarineTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff re-rates for the nightly close. */
export function isApacMarineTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff enriches for the claims handler queue. */
export function isApacMarineTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine tariff reconciles for the nightly close. */
export function isApacMarineTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff posts after the broker amends the slip. */
export function isApacMarineTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff posts when the surveyor report arrives. */
export function isApacMarineTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

