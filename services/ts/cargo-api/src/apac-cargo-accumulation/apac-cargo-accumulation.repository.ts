// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-accumulation - for sanction screening

import { Pool } from 'pg';
import { ApacCargoAccumulation } from './apac-cargo-accumulation.model';

export class ApacCargoAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacCargoAccumulation[]> {
    const { rows } = await this.pool.query<ApacCargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", remarks AS "remarks" FROM qnm.apac_cargo_accumulation WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacCargoAccumulation[]> {
    const { rows } = await this.pool.query<ApacCargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", remarks AS "remarks" FROM qnm.apac_cargo_accumulation WHERE country_code = $1 ORDER BY cargo_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacCargoAccumulation[]> {
    const { rows } = await this.pool.query<ApacCargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", remarks AS "remarks" FROM qnm.apac_cargo_accumulation WHERE remarks = $1 ORDER BY cargo_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac cargo accumulation re-rates for the monthly bordereau. */
export function isApacCargoAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation reverses so finance can reconcile. */
export function isApacCargoAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation reports on so finance can reconcile. */
export function isApacCargoAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation validates when the surveyor report arrives. */
export function isApacCargoAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation flags when the surveyor report arrives. */
export function isApacCargoAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation approves for the claims handler queue. */
export function isApacCargoAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

