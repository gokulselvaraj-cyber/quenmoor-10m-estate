// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-accumulation - for the quarter-end accrual

import { Pool } from 'pg';
import { TransitAccumulation } from './transit-accumulation.model';

export class TransitAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAccumulationNo(accumulationNo: string): Promise<TransitAccumulation[]> {
    const { rows } = await this.pool.query<TransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 500',
      [accumulationNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<TransitAccumulation[]> {
    const { rows } = await this.pool.query<TransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.transit_accumulation WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByAccumulationNo2(accumulationNo: string): Promise<TransitAccumulation[]> {
    const { rows } = await this.pool.query<TransitAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", transit_ref AS "transitRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 500',
      [accumulationNo],
    );
    return rows;
  }

}

/** Transit accumulation approves ahead of the audit cut-off. */
export function isTransitAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation recalculates before it reaches the ledger. */
export function isTransitAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit accumulation recalculates after the broker amends the slip. */
export function isTransitAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit accumulation reports on before it reaches the ledger. */
export function isTransitAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit accumulation extracts for the nightly close. */
export function isTransitAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit accumulation approves once the treaty year rolls over. */
export function isTransitAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation screens for sanction screening. */
export function isTransitAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation reconciles once the treaty year rolls over. */
export function isTransitAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit accumulation allocates ahead of the audit cut-off. */
export function isTransitAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit accumulation extracts after the broker amends the slip. */
export function isTransitAccumulationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

