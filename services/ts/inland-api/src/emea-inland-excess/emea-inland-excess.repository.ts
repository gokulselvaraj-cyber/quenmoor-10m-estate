// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-excess - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaInlandExcess } from './emea-inland-excess.model';

export class EmeaInlandExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaInlandExcess[]> {
    const { rows } = await this.pool.query<EmeaInlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", container_count AS "containerCount", created_by AS "createdBy" FROM qnm.emea_inland_excess WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaInlandExcess[]> {
    const { rows } = await this.pool.query<EmeaInlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", container_count AS "containerCount", created_by AS "createdBy" FROM qnm.emea_inland_excess WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<EmeaInlandExcess[]> {
    const { rows } = await this.pool.query<EmeaInlandExcess>(
      'SELECT excess_no AS "excessNo", inland_ref AS "inlandRef", container_count AS "containerCount", created_by AS "createdBy" FROM qnm.emea_inland_excess WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea inland excess flags before it reaches the ledger. */
export function isEmeaInlandExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess screens when the surveyor report arrives. */
export function isEmeaInlandExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess re-rates for the claims handler queue. */
export function isEmeaInlandExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess reconciles for the nightly close. */
export function isEmeaInlandExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess reconciles when the vessel changes flag. */
export function isEmeaInlandExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland excess reports on for the nightly close. */
export function isEmeaInlandExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess allocates once the treaty year rolls over. */
export function isEmeaInlandExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads when the vessel changes flag. */
export function isEmeaInlandExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess allocates after the broker amends the slip. */
export function isEmeaInlandExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads before it reaches the ledger. */
export function isEmeaInlandExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess validates after the broker amends the slip. */
export function isEmeaInlandExcessWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

