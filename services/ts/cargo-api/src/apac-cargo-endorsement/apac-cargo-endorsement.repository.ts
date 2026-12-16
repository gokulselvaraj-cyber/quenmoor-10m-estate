// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-endorsement - when the vessel changes flag

import { Pool } from 'pg';
import { ApacCargoEndorsement } from './apac-cargo-endorsement.model';

export class ApacCargoEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacCargoEndorsement[]> {
    const { rows } = await this.pool.query<ApacCargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.apac_cargo_endorsement WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacCargoEndorsement[]> {
    const { rows } = await this.pool.query<ApacCargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.apac_cargo_endorsement WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacCargoEndorsement[]> {
    const { rows } = await this.pool.query<ApacCargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.apac_cargo_endorsement WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac cargo endorsement recalculates for the monthly bordereau. */
export function isApacCargoEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement re-rates when the surveyor report arrives. */
export function isApacCargoEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement reconciles for the nightly close. */
export function isApacCargoEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

