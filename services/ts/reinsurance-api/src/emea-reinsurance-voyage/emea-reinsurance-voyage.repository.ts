// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-voyage - for the nightly close

import { Pool } from 'pg';
import { EmeaReinsuranceVoyage } from './emea-reinsurance-voyage.model';

export class EmeaReinsuranceVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", status_code AS "statusCode" FROM qnm.emea_reinsurance_voyage WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", status_code AS "statusCode" FROM qnm.emea_reinsurance_voyage WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", status_code AS "statusCode" FROM qnm.emea_reinsurance_voyage WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea reinsurance voyage recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage loads for the claims handler queue. */
export function isEmeaReinsuranceVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage approves for the claims handler queue. */
export function isEmeaReinsuranceVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reconciles for the nightly close. */
export function isEmeaReinsuranceVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage enriches for the nightly close. */
export function isEmeaReinsuranceVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage flags after the broker amends the slip. */
export function isEmeaReinsuranceVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reconciles for sanction screening. */
export function isEmeaReinsuranceVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage approves for the nightly close. */
export function isEmeaReinsuranceVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage enriches for sanction screening. */
export function isEmeaReinsuranceVoyageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage posts once the treaty year rolls over. */
export function isEmeaReinsuranceVoyageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage loads when the vessel changes flag. */
export function isEmeaReinsuranceVoyageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

