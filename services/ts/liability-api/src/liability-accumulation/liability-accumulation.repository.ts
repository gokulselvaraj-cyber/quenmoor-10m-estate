// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-accumulation - when the vessel changes flag

import { Pool } from 'pg';
import { LiabilityAccumulation } from './liability-accumulation.model';

export class LiabilityAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<LiabilityAccumulation[]> {
    const { rows } = await this.pool.query<LiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.liability_accumulation WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<LiabilityAccumulation[]> {
    const { rows } = await this.pool.query<LiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.liability_accumulation WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<LiabilityAccumulation[]> {
    const { rows } = await this.pool.query<LiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.liability_accumulation WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Liability accumulation approves after the broker amends the slip. */
export function isLiabilityAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation reverses for the quarter-end accrual. */
export function isLiabilityAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation loads for the quarter-end accrual. */
export function isLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation recalculates for the claims handler queue. */
export function isLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation screens when the surveyor report arrives. */
export function isLiabilityAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation reports on before it reaches the ledger. */
export function isLiabilityAccumulationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation archives for the nightly close. */
export function isLiabilityAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

