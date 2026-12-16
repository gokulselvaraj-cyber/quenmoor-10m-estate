// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-policy - for the quarter-end accrual

import { Pool } from 'pg';
import { CargoPolicy } from './cargo-policy.model';

export class CargoPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<CargoPolicy[]> {
    const { rows } = await this.pool.query<CargoPolicy>(
      'SELECT policy_no AS "policyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.cargo_policy WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<CargoPolicy[]> {
    const { rows } = await this.pool.query<CargoPolicy>(
      'SELECT policy_no AS "policyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.cargo_policy WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<CargoPolicy[]> {
    const { rows } = await this.pool.query<CargoPolicy>(
      'SELECT policy_no AS "policyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", port_of_loading AS "portOfLoading" FROM qnm.cargo_policy WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Cargo policy archives for sanction screening. */
export function isCargoPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo policy approves for sanction screening. */
export function isCargoPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo policy reports on for the claims handler queue. */
export function isCargoPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo policy archives after the broker amends the slip. */
export function isCargoPolicyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo policy approves after the broker amends the slip. */
export function isCargoPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

