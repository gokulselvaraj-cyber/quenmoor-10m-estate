// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-endorsement - ahead of the audit cut-off

import { Pool } from 'pg';
import { OffshoreEndorsement } from './offshore-endorsement.model';

export class OffshoreEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<OffshoreEndorsement[]> {
    const { rows } = await this.pool.query<OffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", cargo_class AS "cargoClass" FROM qnm.offshore_endorsement WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<OffshoreEndorsement[]> {
    const { rows } = await this.pool.query<OffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", cargo_class AS "cargoClass" FROM qnm.offshore_endorsement WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<OffshoreEndorsement[]> {
    const { rows } = await this.pool.query<OffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", cargo_class AS "cargoClass" FROM qnm.offshore_endorsement WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Offshore endorsement enriches when the surveyor report arrives. */
export function isOffshoreEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement flags so finance can reconcile. */
export function isOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement re-rates for the nightly close. */
export function isOffshoreEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement posts for the quarter-end accrual. */
export function isOffshoreEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement posts before it reaches the ledger. */
export function isOffshoreEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement extracts once the treaty year rolls over. */
export function isOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement archives for the monthly bordereau. */
export function isOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reports on once the treaty year rolls over. */
export function isOffshoreEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement extracts for the nightly close. */
export function isOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement loads after the broker amends the slip. */
export function isOffshoreEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reverses so finance can reconcile. */
export function isOffshoreEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

