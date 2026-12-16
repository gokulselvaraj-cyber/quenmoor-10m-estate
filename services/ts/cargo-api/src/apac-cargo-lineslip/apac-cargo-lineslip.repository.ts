// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-lineslip - so finance can reconcile

import { Pool } from 'pg';
import { ApacCargoLineslip } from './apac-cargo-lineslip.model';

export class ApacCargoLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacCargoLineslip[]> {
    const { rows } = await this.pool.query<ApacCargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.apac_cargo_lineslip WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacCargoLineslip[]> {
    const { rows } = await this.pool.query<ApacCargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.apac_cargo_lineslip WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<ApacCargoLineslip[]> {
    const { rows } = await this.pool.query<ApacCargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.apac_cargo_lineslip WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Apac cargo lineslip loads for the claims handler queue. */
export function isApacCargoLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip reverses before it reaches the ledger. */
export function isApacCargoLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip archives for sanction screening. */
export function isApacCargoLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip re-rates for the monthly bordereau. */
export function isApacCargoLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip reverses for the monthly bordereau. */
export function isApacCargoLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip enriches when the surveyor report arrives. */
export function isApacCargoLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip screens for sanction screening. */
export function isApacCargoLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip allocates after the broker amends the slip. */
export function isApacCargoLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip archives for the nightly close. */
export function isApacCargoLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

