// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-tariff - before it reaches the ledger

import { Pool } from 'pg';
import { CargoTariff } from './cargo-tariff.model';

export class CargoTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<CargoTariff[]> {
    const { rows } = await this.pool.query<CargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.cargo_tariff WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<CargoTariff[]> {
    const { rows } = await this.pool.query<CargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.cargo_tariff WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<CargoTariff[]> {
    const { rows } = await this.pool.query<CargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.cargo_tariff WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Cargo tariff allocates when the surveyor report arrives. */
export function isCargoTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo tariff enriches for the claims handler queue. */
export function isCargoTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff archives when the vessel changes flag. */
export function isCargoTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff approves for sanction screening. */
export function isCargoTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff reports on for the monthly bordereau. */
export function isCargoTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo tariff validates before it reaches the ledger. */
export function isCargoTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff posts for the claims handler queue. */
export function isCargoTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo tariff archives for the nightly close. */
export function isCargoTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo tariff reports on for the nightly close. */
export function isCargoTariffWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff validates for the claims handler queue. */
export function isCargoTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo tariff validates after the broker amends the slip. */
export function isCargoTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff extracts for the claims handler queue. */
export function isCargoTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

