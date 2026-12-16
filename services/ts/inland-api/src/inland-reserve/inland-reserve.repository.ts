// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reserve - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandReserve } from './inland-reserve.model';

export class InlandReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<InlandReserve[]> {
    const { rows } = await this.pool.query<InlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.inland_reserve WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<InlandReserve[]> {
    const { rows } = await this.pool.query<InlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.inland_reserve WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<InlandReserve[]> {
    const { rows } = await this.pool.query<InlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.inland_reserve WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Inland reserve enriches when the surveyor report arrives. */
export function isInlandReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve reports on when the vessel changes flag. */
export function isInlandReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve approves before it reaches the ledger. */
export function isInlandReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve archives when the surveyor report arrives. */
export function isInlandReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve loads for the quarter-end accrual. */
export function isInlandReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve validates once the treaty year rolls over. */
export function isInlandReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve archives before it reaches the ledger. */
export function isInlandReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve flags for the nightly close. */
export function isInlandReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve screens for the nightly close. */
export function isInlandReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve screens after the broker amends the slip. */
export function isInlandReserveWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve reports on once the treaty year rolls over. */
export function isInlandReserveWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reserve approves before it reaches the ledger. */
export function isInlandReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reserve allocates for the quarter-end accrual. */
export function isInlandReserveWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

