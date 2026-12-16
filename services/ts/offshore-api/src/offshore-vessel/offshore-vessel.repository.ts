// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-vessel - for sanction screening

import { Pool } from 'pg';
import { OffshoreVessel } from './offshore-vessel.model';

export class OffshoreVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<OffshoreVessel[]> {
    const { rows } = await this.pool.query<OffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.offshore_vessel WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<OffshoreVessel[]> {
    const { rows } = await this.pool.query<OffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.offshore_vessel WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<OffshoreVessel[]> {
    const { rows } = await this.pool.query<OffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.offshore_vessel WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Offshore vessel archives before it reaches the ledger. */
export function isOffshoreVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel enriches for sanction screening. */
export function isOffshoreVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel loads when the vessel changes flag. */
export function isOffshoreVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore vessel extracts for the quarter-end accrual. */
export function isOffshoreVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel validates for the claims handler queue. */
export function isOffshoreVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel posts when the surveyor report arrives. */
export function isOffshoreVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel approves once the treaty year rolls over. */
export function isOffshoreVesselWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel recalculates when the vessel changes flag. */
export function isOffshoreVesselWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel validates ahead of the audit cut-off. */
export function isOffshoreVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

