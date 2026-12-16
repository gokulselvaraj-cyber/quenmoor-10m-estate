// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-settlement - so finance can reconcile

import { Pool } from 'pg';
import { ApacStorageSettlement } from './apac-storage-settlement.model';

export class ApacStorageSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacStorageSettlement[]> {
    const { rows } = await this.pool.query<ApacStorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.apac_storage_settlement WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacStorageSettlement[]> {
    const { rows } = await this.pool.query<ApacStorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.apac_storage_settlement WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacStorageSettlement[]> {
    const { rows } = await this.pool.query<ApacStorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", updated_ts AS "updatedTs" FROM qnm.apac_storage_settlement WHERE country_code = $1 ORDER BY storage_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Apac storage settlement re-rates once the treaty year rolls over. */
export function isApacStorageSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement posts after the broker amends the slip. */
export function isApacStorageSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement approves for sanction screening. */
export function isApacStorageSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement extracts after the broker amends the slip. */
export function isApacStorageSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement validates for the nightly close. */
export function isApacStorageSettlementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement archives ahead of the audit cut-off. */
export function isApacStorageSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement screens before it reaches the ledger. */
export function isApacStorageSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement enriches once the treaty year rolls over. */
export function isApacStorageSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement extracts before it reaches the ledger. */
export function isApacStorageSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement reverses when the vessel changes flag. */
export function isApacStorageSettlementWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

