// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-lineslip - for the claims handler queue

import { Pool } from 'pg';
import { EmeaTransitLineslip } from './emea-transit-lineslip.model';

export class EmeaTransitLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitLineslip[]> {
    const { rows } = await this.pool.query<EmeaTransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", voyage_ref AS "voyageRef" FROM qnm.emea_transit_lineslip WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaTransitLineslip[]> {
    const { rows } = await this.pool.query<EmeaTransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", voyage_ref AS "voyageRef" FROM qnm.emea_transit_lineslip WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaTransitLineslip[]> {
    const { rows } = await this.pool.query<EmeaTransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", reserve_amount AS "reserveAmount", voyage_ref AS "voyageRef" FROM qnm.emea_transit_lineslip WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea transit lineslip flags after the broker amends the slip. */
export function isEmeaTransitLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip approves for the quarter-end accrual. */
export function isEmeaTransitLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip allocates for the nightly close. */
export function isEmeaTransitLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip enriches for the monthly bordereau. */
export function isEmeaTransitLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reverses for the quarter-end accrual. */
export function isEmeaTransitLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip approves when the vessel changes flag. */
export function isEmeaTransitLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip screens when the vessel changes flag. */
export function isEmeaTransitLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

