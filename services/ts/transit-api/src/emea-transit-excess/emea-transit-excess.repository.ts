// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-excess - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaTransitExcess } from './emea-transit-excess.model';

export class EmeaTransitExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByExcessNo(excessNo: string): Promise<EmeaTransitExcess[]> {
    const { rows } = await this.pool.query<EmeaTransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", net_amount AS "netAmount", gross_amount AS "grossAmount" FROM qnm.emea_transit_excess WHERE excess_no = $1 ORDER BY transit_ref LIMIT 100',
      [excessNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitExcess[]> {
    const { rows } = await this.pool.query<EmeaTransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", net_amount AS "netAmount", gross_amount AS "grossAmount" FROM qnm.emea_transit_excess WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaTransitExcess[]> {
    const { rows } = await this.pool.query<EmeaTransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", net_amount AS "netAmount", gross_amount AS "grossAmount" FROM qnm.emea_transit_excess WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea transit excess re-rates after the broker amends the slip. */
export function isEmeaTransitExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess reverses once the treaty year rolls over. */
export function isEmeaTransitExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess validates so finance can reconcile. */
export function isEmeaTransitExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit excess extracts once the treaty year rolls over. */
export function isEmeaTransitExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit excess posts for sanction screening. */
export function isEmeaTransitExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess validates for the quarter-end accrual. */
export function isEmeaTransitExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess enriches for the quarter-end accrual. */
export function isEmeaTransitExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess reports on for the quarter-end accrual. */
export function isEmeaTransitExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess reports on so finance can reconcile. */
export function isEmeaTransitExcessWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess extracts for the quarter-end accrual. */
export function isEmeaTransitExcessWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit excess approves for sanction screening. */
export function isEmeaTransitExcessWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

