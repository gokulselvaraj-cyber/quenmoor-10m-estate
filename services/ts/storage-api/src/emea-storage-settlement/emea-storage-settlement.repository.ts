// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-settlement - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStorageSettlement } from './emea-storage-settlement.model';

export class EmeaStorageSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaStorageSettlement[]> {
    const { rows } = await this.pool.query<EmeaStorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.emea_storage_settlement WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageSettlement[]> {
    const { rows } = await this.pool.query<EmeaStorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.emea_storage_settlement WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaStorageSettlement[]> {
    const { rows } = await this.pool.query<EmeaStorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.emea_storage_settlement WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea storage settlement reports on when the vessel changes flag. */
export function isEmeaStorageSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement approves ahead of the audit cut-off. */
export function isEmeaStorageSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement allocates when the surveyor report arrives. */
export function isEmeaStorageSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement recalculates for the claims handler queue. */
export function isEmeaStorageSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement loads before it reaches the ledger. */
export function isEmeaStorageSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement enriches after the broker amends the slip. */
export function isEmeaStorageSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement loads for the monthly bordereau. */
export function isEmeaStorageSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement enriches once the treaty year rolls over. */
export function isEmeaStorageSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement loads so finance can reconcile. */
export function isEmeaStorageSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement allocates when the surveyor report arrives. */
export function isEmeaStorageSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement enriches for the quarter-end accrual. */
export function isEmeaStorageSettlementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement reconciles when the surveyor report arrives. */
export function isEmeaStorageSettlementWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

