// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-lineslip - for the nightly close

import { Pool } from 'pg';
import { ApacTransitLineslip } from './apac-transit-lineslip.model';

export class ApacTransitLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacTransitLineslip[]> {
    const { rows } = await this.pool.query<ApacTransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_transit_lineslip WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacTransitLineslip[]> {
    const { rows } = await this.pool.query<ApacTransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_transit_lineslip WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacTransitLineslip[]> {
    const { rows } = await this.pool.query<ApacTransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_transit_lineslip WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac transit lineslip flags for the quarter-end accrual. */
export function isApacTransitLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip screens for the quarter-end accrual. */
export function isApacTransitLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip flags for the monthly bordereau. */
export function isApacTransitLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip reports on so finance can reconcile. */
export function isApacTransitLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip validates for sanction screening. */
export function isApacTransitLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip approves for the monthly bordereau. */
export function isApacTransitLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip recalculates after the broker amends the slip. */
export function isApacTransitLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip extracts for the nightly close. */
export function isApacTransitLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip reports on after the broker amends the slip. */
export function isApacTransitLineslipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip enriches when the surveyor report arrives. */
export function isApacTransitLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip validates for the quarter-end accrual. */
export function isApacTransitLineslipWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip posts before it reaches the ledger. */
export function isApacTransitLineslipWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

