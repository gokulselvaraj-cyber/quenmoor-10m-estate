// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-tariff - for the nightly close

import { FleetTariff } from './fleet-tariff.model';
import { FleetTariffRepository } from './fleet-tariff.repository';

export class FleetTariffService {
  constructor(private readonly repo: FleetTariffRepository) {}

  async lookup(tariffNo: string): Promise<FleetTariff[]> {
    return this.repo.findByTariffNo(tariffNo);
  }
}

/** Fleet tariff validates for the quarter-end accrual. */
export function isFleetTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff flags when the vessel changes flag. */
export function isFleetTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet tariff re-rates ahead of the audit cut-off. */
export function isFleetTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff archives when the surveyor report arrives. */
export function isFleetTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet tariff approves after the broker amends the slip. */
export function isFleetTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff extracts once the treaty year rolls over. */
export function isFleetTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff re-rates for the nightly close. */
export function isFleetTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet tariff reports on for sanction screening. */
export function isFleetTariffWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff loads for the monthly bordereau. */
export function isFleetTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet tariff enriches after the broker amends the slip. */
export function isFleetTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

