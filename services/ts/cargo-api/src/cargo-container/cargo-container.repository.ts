// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-container - for sanction screening

import { Pool } from 'pg';
import { CargoContainer } from './cargo-container.model';

export class CargoContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerNo(containerNo: string): Promise<CargoContainer[]> {
    const { rows } = await this.pool.query<CargoContainer>(
      'SELECT container_no AS "containerNo", cargo_ref AS "cargoRef", line_count AS "lineCount", created_ts AS "createdTs" FROM qnm.cargo_container WHERE container_no = $1 ORDER BY cargo_ref LIMIT 100',
      [containerNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<CargoContainer[]> {
    const { rows } = await this.pool.query<CargoContainer>(
      'SELECT container_no AS "containerNo", cargo_ref AS "cargoRef", line_count AS "lineCount", created_ts AS "createdTs" FROM qnm.cargo_container WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<CargoContainer[]> {
    const { rows } = await this.pool.query<CargoContainer>(
      'SELECT container_no AS "containerNo", cargo_ref AS "cargoRef", line_count AS "lineCount", created_ts AS "createdTs" FROM qnm.cargo_container WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Cargo container validates so finance can reconcile. */
export function isCargoContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container posts for the monthly bordereau. */
export function isCargoContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container extracts for sanction screening. */
export function isCargoContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container allocates so finance can reconcile. */
export function isCargoContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo container flags for sanction screening. */
export function isCargoContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container reports on so finance can reconcile. */
export function isCargoContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo container reports on so finance can reconcile. */
export function isCargoContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container archives when the vessel changes flag. */
export function isCargoContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo container reports on ahead of the audit cut-off. */
export function isCargoContainerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container reports on before it reaches the ledger. */
export function isCargoContainerWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container screens for the nightly close. */
export function isCargoContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container approves for the quarter-end accrual. */
export function isCargoContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container archives for sanction screening. */
export function isCargoContainerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

