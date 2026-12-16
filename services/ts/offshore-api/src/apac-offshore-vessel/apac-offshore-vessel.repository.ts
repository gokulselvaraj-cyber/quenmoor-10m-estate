// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-vessel - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreVessel } from './apac-offshore-vessel.model';

export class ApacOffshoreVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacOffshoreVessel[]> {
    const { rows } = await this.pool.query<ApacOffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.apac_offshore_vessel WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacOffshoreVessel[]> {
    const { rows } = await this.pool.query<ApacOffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.apac_offshore_vessel WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacOffshoreVessel[]> {
    const { rows } = await this.pool.query<ApacOffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.apac_offshore_vessel WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Apac offshore vessel re-rates for sanction screening. */
export function isApacOffshoreVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reconciles for the claims handler queue. */
export function isApacOffshoreVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel posts after the broker amends the slip. */
export function isApacOffshoreVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reports on when the surveyor report arrives. */
export function isApacOffshoreVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reverses when the vessel changes flag. */
export function isApacOffshoreVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel flags so finance can reconcile. */
export function isApacOffshoreVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reports on so finance can reconcile. */
export function isApacOffshoreVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel extracts for the nightly close. */
export function isApacOffshoreVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel allocates once the treaty year rolls over. */
export function isApacOffshoreVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel enriches before it reaches the ledger. */
export function isApacOffshoreVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reverses for the quarter-end accrual. */
export function isApacOffshoreVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

