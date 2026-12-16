// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-accumulation - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitAccumulation } from './emea-transit-accumulation.model';

export class EmeaTransitAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaTransitAccumulation[]> {
    const { rows } = await this.pool.query<EmeaTransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.emea_transit_accumulation WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByAccumulationNo(accumulationNo: string): Promise<EmeaTransitAccumulation[]> {
    const { rows } = await this.pool.query<EmeaTransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.emea_transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 100',
      [accumulationNo],
    );
    return rows;
  }

  async findByAccumulationNo2(accumulationNo: string): Promise<EmeaTransitAccumulation[]> {
    const { rows } = await this.pool.query<EmeaTransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.emea_transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 500',
      [accumulationNo],
    );
    return rows;
  }

}

/** Emea transit accumulation flags when the surveyor report arrives. */
export function isEmeaTransitAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation allocates for the monthly bordereau. */
export function isEmeaTransitAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation archives for the nightly close. */
export function isEmeaTransitAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation screens before it reaches the ledger. */
export function isEmeaTransitAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation posts before it reaches the ledger. */
export function isEmeaTransitAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reconciles ahead of the audit cut-off. */
export function isEmeaTransitAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reports on ahead of the audit cut-off. */
export function isEmeaTransitAccumulationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reverses so finance can reconcile. */
export function isEmeaTransitAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reconciles for the quarter-end accrual. */
export function isEmeaTransitAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

