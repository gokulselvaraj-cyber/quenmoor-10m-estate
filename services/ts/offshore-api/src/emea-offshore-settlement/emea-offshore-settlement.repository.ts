// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-settlement - for sanction screening

import { Pool } from 'pg';
import { EmeaOffshoreSettlement } from './emea-offshore-settlement.model';

export class EmeaOffshoreSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaOffshoreSettlement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", remarks AS "remarks" FROM qnm.emea_offshore_settlement WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaOffshoreSettlement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", remarks AS "remarks" FROM qnm.emea_offshore_settlement WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreSettlement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", remarks AS "remarks" FROM qnm.emea_offshore_settlement WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore settlement extracts after the broker amends the slip. */
export function isEmeaOffshoreSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement extracts for the nightly close. */
export function isEmeaOffshoreSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement screens for the quarter-end accrual. */
export function isEmeaOffshoreSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement extracts when the surveyor report arrives. */
export function isEmeaOffshoreSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement extracts for the quarter-end accrual. */
export function isEmeaOffshoreSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reverses ahead of the audit cut-off. */
export function isEmeaOffshoreSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement extracts before it reaches the ledger. */
export function isEmeaOffshoreSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

