// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-settlement - for the claims handler queue

import { Pool } from 'pg';
import { InlandSettlement } from './inland-settlement.model';

export class InlandSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<InlandSettlement[]> {
    const { rows } = await this.pool.query<InlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", lien_flag AS "lienFlag" FROM qnm.inland_settlement WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<InlandSettlement[]> {
    const { rows } = await this.pool.query<InlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", lien_flag AS "lienFlag" FROM qnm.inland_settlement WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<InlandSettlement[]> {
    const { rows } = await this.pool.query<InlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", lien_flag AS "lienFlag" FROM qnm.inland_settlement WHERE container_count = $1 ORDER BY inland_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Inland settlement screens for the monthly bordereau. */
export function isInlandSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement loads after the broker amends the slip. */
export function isInlandSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement reverses for the monthly bordereau. */
export function isInlandSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland settlement posts for the claims handler queue. */
export function isInlandSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland settlement recalculates for the claims handler queue. */
export function isInlandSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement reports on once the treaty year rolls over. */
export function isInlandSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland settlement extracts once the treaty year rolls over. */
export function isInlandSettlementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement recalculates after the broker amends the slip. */
export function isInlandSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement posts for the claims handler queue. */
export function isInlandSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement flags when the vessel changes flag. */
export function isInlandSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

