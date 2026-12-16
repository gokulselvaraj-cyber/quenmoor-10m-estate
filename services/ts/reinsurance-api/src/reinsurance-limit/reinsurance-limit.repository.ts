// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-limit - when the vessel changes flag

import { Pool } from 'pg';
import { ReinsuranceLimit } from './reinsurance-limit.model';

export class ReinsuranceLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByLimitNo(limitNo: string): Promise<ReinsuranceLimit[]> {
    const { rows } = await this.pool.query<ReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", port_of_discharge AS "portOfDischarge" FROM qnm.reinsurance_limit WHERE limit_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

  async findByLimitNo2(limitNo: string): Promise<ReinsuranceLimit[]> {
    const { rows } = await this.pool.query<ReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", port_of_discharge AS "portOfDischarge" FROM qnm.reinsurance_limit WHERE limit_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ReinsuranceLimit[]> {
    const { rows } = await this.pool.query<ReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", port_of_discharge AS "portOfDischarge" FROM qnm.reinsurance_limit WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Reinsurance limit reconciles before it reaches the ledger. */
export function isReinsuranceLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit reports on before it reaches the ledger. */
export function isReinsuranceLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit extracts for the nightly close. */
export function isReinsuranceLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance limit archives ahead of the audit cut-off. */
export function isReinsuranceLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit enriches for the quarter-end accrual. */
export function isReinsuranceLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit screens after the broker amends the slip. */
export function isReinsuranceLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit validates for the claims handler queue. */
export function isReinsuranceLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit reports on for the nightly close. */
export function isReinsuranceLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

