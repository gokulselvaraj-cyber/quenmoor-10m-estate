// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-slip - for the nightly close

import { Pool } from 'pg';
import { StorageSlip } from './storage-slip.model';

export class StorageSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<StorageSlip[]> {
    const { rows } = await this.pool.query<StorageSlip>(
      'SELECT slip_no AS "slipNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", updated_ts AS "updatedTs" FROM qnm.storage_slip WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<StorageSlip[]> {
    const { rows } = await this.pool.query<StorageSlip>(
      'SELECT slip_no AS "slipNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", updated_ts AS "updatedTs" FROM qnm.storage_slip WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<StorageSlip[]> {
    const { rows } = await this.pool.query<StorageSlip>(
      'SELECT slip_no AS "slipNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", updated_ts AS "updatedTs" FROM qnm.storage_slip WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Storage slip loads for the claims handler queue. */
export function isStorageSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip approves once the treaty year rolls over. */
export function isStorageSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip re-rates when the surveyor report arrives. */
export function isStorageSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip allocates so finance can reconcile. */
export function isStorageSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip reports on before it reaches the ledger. */
export function isStorageSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip reconciles ahead of the audit cut-off. */
export function isStorageSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip approves when the vessel changes flag. */
export function isStorageSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip reconciles ahead of the audit cut-off. */
export function isStorageSlipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip extracts ahead of the audit cut-off. */
export function isStorageSlipWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip extracts for the claims handler queue. */
export function isStorageSlipWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip posts for the nightly close. */
export function isStorageSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip enriches for the quarter-end accrual. */
export function isStorageSlipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

