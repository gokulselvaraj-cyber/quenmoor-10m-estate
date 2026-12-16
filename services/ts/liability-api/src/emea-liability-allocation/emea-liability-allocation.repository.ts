// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-allocation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityAllocation } from './emea-liability-allocation.model';

export class EmeaLiabilityAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaLiabilityAllocation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAllocation>(
      'SELECT allocation_no AS "allocationNo", liability_ref AS "liabilityRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.emea_liability_allocation WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaLiabilityAllocation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAllocation>(
      'SELECT allocation_no AS "allocationNo", liability_ref AS "liabilityRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.emea_liability_allocation WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaLiabilityAllocation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAllocation>(
      'SELECT allocation_no AS "allocationNo", liability_ref AS "liabilityRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.emea_liability_allocation WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea liability allocation flags before it reaches the ledger. */
export function isEmeaLiabilityAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation loads for the nightly close. */
export function isEmeaLiabilityAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation enriches ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation archives for the claims handler queue. */
export function isEmeaLiabilityAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

