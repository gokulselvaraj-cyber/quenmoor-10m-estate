// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-instalment - so finance can reconcile

import { Pool } from 'pg';
import { TransitInstalment } from './transit-instalment.model';

export class TransitInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<TransitInstalment[]> {
    const { rows } = await this.pool.query<TransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", quantity AS "quantity", tax_amount AS "taxAmount" FROM qnm.transit_instalment WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<TransitInstalment[]> {
    const { rows } = await this.pool.query<TransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", quantity AS "quantity", tax_amount AS "taxAmount" FROM qnm.transit_instalment WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<TransitInstalment[]> {
    const { rows } = await this.pool.query<TransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", quantity AS "quantity", tax_amount AS "taxAmount" FROM qnm.transit_instalment WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Transit instalment approves ahead of the audit cut-off. */
export function isTransitInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment recalculates once the treaty year rolls over. */
export function isTransitInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment posts for sanction screening. */
export function isTransitInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment allocates for the monthly bordereau. */
export function isTransitInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment enriches after the broker amends the slip. */
export function isTransitInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit instalment recalculates once the treaty year rolls over. */
export function isTransitInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment enriches for the claims handler queue. */
export function isTransitInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment screens after the broker amends the slip. */
export function isTransitInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment re-rates ahead of the audit cut-off. */
export function isTransitInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment extracts so finance can reconcile. */
export function isTransitInstalmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment flags for the quarter-end accrual. */
export function isTransitInstalmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

