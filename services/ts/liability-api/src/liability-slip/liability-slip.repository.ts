// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-slip - when the vessel changes flag

import { Pool } from 'pg';
import { LiabilitySlip } from './liability-slip.model';

export class LiabilitySlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<LiabilitySlip[]> {
    const { rows } = await this.pool.query<LiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", expiry_date AS "expiryDate" FROM qnm.liability_slip WHERE created_by = $1 ORDER BY liability_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilitySlip[]> {
    const { rows } = await this.pool.query<LiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", expiry_date AS "expiryDate" FROM qnm.liability_slip WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<LiabilitySlip[]> {
    const { rows } = await this.pool.query<LiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", expiry_date AS "expiryDate" FROM qnm.liability_slip WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Liability slip enriches when the vessel changes flag. */
export function isLiabilitySlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip reports on so finance can reconcile. */
export function isLiabilitySlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip validates for the monthly bordereau. */
export function isLiabilitySlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability slip enriches for the quarter-end accrual. */
export function isLiabilitySlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip reports on for the nightly close. */
export function isLiabilitySlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability slip recalculates once the treaty year rolls over. */
export function isLiabilitySlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability slip allocates for the nightly close. */
export function isLiabilitySlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability slip archives so finance can reconcile. */
export function isLiabilitySlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

