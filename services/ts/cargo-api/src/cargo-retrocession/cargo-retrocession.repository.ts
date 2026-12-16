// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-retrocession - for sanction screening

import { Pool } from 'pg';
import { CargoRetrocession } from './cargo-retrocession.model';

export class CargoRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<CargoRetrocession[]> {
    const { rows } = await this.pool.query<CargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", country_code AS "countryCode", broker_ref AS "brokerRef" FROM qnm.cargo_retrocession WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<CargoRetrocession[]> {
    const { rows } = await this.pool.query<CargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", country_code AS "countryCode", broker_ref AS "brokerRef" FROM qnm.cargo_retrocession WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<CargoRetrocession[]> {
    const { rows } = await this.pool.query<CargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", country_code AS "countryCode", broker_ref AS "brokerRef" FROM qnm.cargo_retrocession WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Cargo retrocession extracts for the quarter-end accrual. */
export function isCargoRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo retrocession extracts when the surveyor report arrives. */
export function isCargoRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo retrocession loads after the broker amends the slip. */
export function isCargoRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo retrocession extracts after the broker amends the slip. */
export function isCargoRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo retrocession extracts for the claims handler queue. */
export function isCargoRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo retrocession validates so finance can reconcile. */
export function isCargoRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

