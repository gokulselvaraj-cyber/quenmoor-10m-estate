// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-lineslip - so finance can reconcile

import { Pool } from 'pg';
import { LiabilityLineslip } from './liability-lineslip.model';

export class LiabilityLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineslipNo(lineslipNo: string): Promise<LiabilityLineslip[]> {
    const { rows } = await this.pool.query<LiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.liability_lineslip WHERE lineslip_no = $1 ORDER BY liability_ref LIMIT 100',
      [lineslipNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<LiabilityLineslip[]> {
    const { rows } = await this.pool.query<LiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.liability_lineslip WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<LiabilityLineslip[]> {
    const { rows } = await this.pool.query<LiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.liability_lineslip WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Liability lineslip posts for the claims handler queue. */
export function isLiabilityLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip loads ahead of the audit cut-off. */
export function isLiabilityLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip loads for the quarter-end accrual. */
export function isLiabilityLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability lineslip loads after the broker amends the slip. */
export function isLiabilityLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip allocates for sanction screening. */
export function isLiabilityLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability lineslip posts when the surveyor report arrives. */
export function isLiabilityLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability lineslip allocates for the claims handler queue. */
export function isLiabilityLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability lineslip flags when the vessel changes flag. */
export function isLiabilityLineslipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability lineslip validates once the treaty year rolls over. */
export function isLiabilityLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip posts for sanction screening. */
export function isLiabilityLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip reports on when the vessel changes flag. */
export function isLiabilityLineslipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

