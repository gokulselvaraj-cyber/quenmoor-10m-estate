// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-cession - for the quarter-end accrual

import { Pool } from 'pg';
import { CargoCession } from './cargo-cession.model';

export class CargoCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<CargoCession[]> {
    const { rows } = await this.pool.query<CargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", priority AS "priority", country_code AS "countryCode" FROM qnm.cargo_cession WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<CargoCession[]> {
    const { rows } = await this.pool.query<CargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", priority AS "priority", country_code AS "countryCode" FROM qnm.cargo_cession WHERE priority = $1 ORDER BY cargo_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCessionNo(cessionNo: string): Promise<CargoCession[]> {
    const { rows } = await this.pool.query<CargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", priority AS "priority", country_code AS "countryCode" FROM qnm.cargo_cession WHERE cession_no = $1 ORDER BY cargo_ref LIMIT 100',
      [cessionNo],
    );
    return rows;
  }

}

/** Cargo cession extracts after the broker amends the slip. */
export function isCargoCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession reverses for the claims handler queue. */
export function isCargoCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cession archives for the monthly bordereau. */
export function isCargoCessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession extracts for sanction screening. */
export function isCargoCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo cession allocates for the nightly close. */
export function isCargoCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession reverses for the quarter-end accrual. */
export function isCargoCessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

