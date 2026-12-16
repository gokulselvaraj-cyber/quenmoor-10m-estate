// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-commission - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaCargoCommission } from './emea-cargo-commission.model';

export class EmeaCargoCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaCargoCommission[]> {
    const { rows } = await this.pool.query<EmeaCargoCommission>(
      'SELECT commission_no AS "commissionNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_commission WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaCargoCommission[]> {
    const { rows } = await this.pool.query<EmeaCargoCommission>(
      'SELECT commission_no AS "commissionNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_commission WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoCommission[]> {
    const { rows } = await this.pool.query<EmeaCargoCommission>(
      'SELECT commission_no AS "commissionNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_commission WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea cargo commission validates once the treaty year rolls over. */
export function isEmeaCargoCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo commission loads after the broker amends the slip. */
export function isEmeaCargoCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo commission flags so finance can reconcile. */
export function isEmeaCargoCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission enriches after the broker amends the slip. */
export function isEmeaCargoCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo commission approves before it reaches the ledger. */
export function isEmeaCargoCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

