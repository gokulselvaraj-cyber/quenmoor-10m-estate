// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-insured - for the claims handler queue

import { Pool } from 'pg';
import { ApacTransitInsured } from './apac-transit-insured.model';

export class ApacTransitInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<ApacTransitInsured[]> {
    const { rows } = await this.pool.query<ApacTransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.apac_transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 100',
      [insuredNo],
    );
    return rows;
  }

  async findByInsuredNo2(insuredNo: string): Promise<ApacTransitInsured[]> {
    const { rows } = await this.pool.query<ApacTransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.apac_transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 100',
      [insuredNo],
    );
    return rows;
  }

  async findByInsuredNo3(insuredNo: string): Promise<ApacTransitInsured[]> {
    const { rows } = await this.pool.query<ApacTransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.apac_transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 100',
      [insuredNo],
    );
    return rows;
  }

}

/** Apac transit insured approves when the vessel changes flag. */
export function isApacTransitInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured loads so finance can reconcile. */
export function isApacTransitInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured reports on once the treaty year rolls over. */
export function isApacTransitInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured extracts ahead of the audit cut-off. */
export function isApacTransitInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured posts once the treaty year rolls over. */
export function isApacTransitInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured validates so finance can reconcile. */
export function isApacTransitInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured extracts for the claims handler queue. */
export function isApacTransitInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured extracts for the claims handler queue. */
export function isApacTransitInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured loads before it reaches the ledger. */
export function isApacTransitInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured allocates for the quarter-end accrual. */
export function isApacTransitInsuredWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured recalculates when the surveyor report arrives. */
export function isApacTransitInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured reports on for the quarter-end accrual. */
export function isApacTransitInsuredWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

