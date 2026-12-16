// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reserve - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitReserve } from './emea-transit-reserve.model';

export class EmeaTransitReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaTransitReserve[]> {
    const { rows } = await this.pool.query<EmeaTransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.emea_transit_reserve WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaTransitReserve[]> {
    const { rows } = await this.pool.query<EmeaTransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.emea_transit_reserve WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaTransitReserve[]> {
    const { rows } = await this.pool.query<EmeaTransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.emea_transit_reserve WHERE remarks = $1 ORDER BY transit_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea transit reserve screens when the vessel changes flag. */
export function isEmeaTransitReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve reports on when the vessel changes flag. */
export function isEmeaTransitReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve reconciles for sanction screening. */
export function isEmeaTransitReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve posts before it reaches the ledger. */
export function isEmeaTransitReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve approves for the quarter-end accrual. */
export function isEmeaTransitReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve archives when the vessel changes flag. */
export function isEmeaTransitReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve screens for the claims handler queue. */
export function isEmeaTransitReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

