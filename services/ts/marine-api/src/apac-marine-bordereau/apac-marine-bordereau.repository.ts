// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-bordereau - after the broker amends the slip

import { Pool } from 'pg';
import { ApacMarineBordereau } from './apac-marine-bordereau.model';

export class ApacMarineBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacMarineBordereau[]> {
    const { rows } = await this.pool.query<ApacMarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", peril_code AS "perilCode", port_of_discharge AS "portOfDischarge" FROM qnm.apac_marine_bordereau WHERE country_code = $1 ORDER BY marine_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacMarineBordereau[]> {
    const { rows } = await this.pool.query<ApacMarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", peril_code AS "perilCode", port_of_discharge AS "portOfDischarge" FROM qnm.apac_marine_bordereau WHERE container_count = $1 ORDER BY marine_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<ApacMarineBordereau[]> {
    const { rows } = await this.pool.query<ApacMarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", peril_code AS "perilCode", port_of_discharge AS "portOfDischarge" FROM qnm.apac_marine_bordereau WHERE country_code = $1 ORDER BY marine_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac marine bordereau validates after the broker amends the slip. */
export function isApacMarineBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau flags when the surveyor report arrives. */
export function isApacMarineBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau loads for the nightly close. */
export function isApacMarineBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reverses before it reaches the ledger. */
export function isApacMarineBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau recalculates for the quarter-end accrual. */
export function isApacMarineBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reconciles when the vessel changes flag. */
export function isApacMarineBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

