// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-hold - for the claims handler queue

import { Pool } from 'pg';
import { ApacReinsuranceHold } from './apac-reinsurance-hold.model';

export class ApacReinsuranceHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacReinsuranceHold[]> {
    const { rows } = await this.pool.query<ApacReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.apac_reinsurance_hold WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacReinsuranceHold[]> {
    const { rows } = await this.pool.query<ApacReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.apac_reinsurance_hold WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacReinsuranceHold[]> {
    const { rows } = await this.pool.query<ApacReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", port_of_loading AS "portOfLoading" FROM qnm.apac_reinsurance_hold WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Apac reinsurance hold allocates when the vessel changes flag. */
export function isApacReinsuranceHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold validates after the broker amends the slip. */
export function isApacReinsuranceHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reports on for the claims handler queue. */
export function isApacReinsuranceHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold posts once the treaty year rolls over. */
export function isApacReinsuranceHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reconciles for the quarter-end accrual. */
export function isApacReinsuranceHoldWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reverses for the nightly close. */
export function isApacReinsuranceHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold allocates for the claims handler queue. */
export function isApacReinsuranceHoldWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold posts ahead of the audit cut-off. */
export function isApacReinsuranceHoldWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold allocates when the vessel changes flag. */
export function isApacReinsuranceHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold flags before it reaches the ledger. */
export function isApacReinsuranceHoldWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold enriches for the claims handler queue. */
export function isApacReinsuranceHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold extracts when the vessel changes flag. */
export function isApacReinsuranceHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold re-rates when the surveyor report arrives. */
export function isApacReinsuranceHoldWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

