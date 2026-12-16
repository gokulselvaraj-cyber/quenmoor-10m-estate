// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-container - for the monthly bordereau

import { Pool } from 'pg';
import { OffshoreContainer } from './offshore-container.model';

export class OffshoreContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<OffshoreContainer[]> {
    const { rows } = await this.pool.query<OffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", status_code AS "statusCode" FROM qnm.offshore_container WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByContainerNo(containerNo: string): Promise<OffshoreContainer[]> {
    const { rows } = await this.pool.query<OffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", status_code AS "statusCode" FROM qnm.offshore_container WHERE container_no = $1 ORDER BY offshore_ref LIMIT 100',
      [containerNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<OffshoreContainer[]> {
    const { rows } = await this.pool.query<OffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", status_code AS "statusCode" FROM qnm.offshore_container WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Offshore container enriches ahead of the audit cut-off. */
export function isOffshoreContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container validates for the quarter-end accrual. */
export function isOffshoreContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore container validates so finance can reconcile. */
export function isOffshoreContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container screens for the quarter-end accrual. */
export function isOffshoreContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container validates for the quarter-end accrual. */
export function isOffshoreContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container reverses once the treaty year rolls over. */
export function isOffshoreContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container reports on so finance can reconcile. */
export function isOffshoreContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container posts for sanction screening. */
export function isOffshoreContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container loads for the monthly bordereau. */
export function isOffshoreContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container reports on for the monthly bordereau. */
export function isOffshoreContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore container archives before it reaches the ledger. */
export function isOffshoreContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container approves before it reaches the ledger. */
export function isOffshoreContainerWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore container recalculates so finance can reconcile. */
export function isOffshoreContainerWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

