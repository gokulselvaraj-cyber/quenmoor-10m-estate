// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-retrocession - for the nightly close

import { Pool } from 'pg';
import { EmeaReinsuranceRetrocession } from './emea-reinsurance-retrocession.model';

export class EmeaReinsuranceRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRetrocessionNo(retrocessionNo: string): Promise<EmeaReinsuranceRetrocession[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.emea_reinsurance_retrocession WHERE retrocession_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaReinsuranceRetrocession[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.emea_reinsurance_retrocession WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaReinsuranceRetrocession[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.emea_reinsurance_retrocession WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea reinsurance retrocession posts before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession screens when the vessel changes flag. */
export function isEmeaReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession reverses after the broker amends the slip. */
export function isEmeaReinsuranceRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession enriches before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession approves for sanction screening. */
export function isEmeaReinsuranceRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession flags for the nightly close. */
export function isEmeaReinsuranceRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession allocates after the broker amends the slip. */
export function isEmeaReinsuranceRetrocessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession approves for the claims handler queue. */
export function isEmeaReinsuranceRetrocessionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession loads when the surveyor report arrives. */
export function isEmeaReinsuranceRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession posts for the quarter-end accrual. */
export function isEmeaReinsuranceRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

