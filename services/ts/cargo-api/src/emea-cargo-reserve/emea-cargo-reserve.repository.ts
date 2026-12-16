// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reserve - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoReserve } from './emea-cargo-reserve.model';

export class EmeaCargoReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaCargoReserve[]> {
    const { rows } = await this.pool.query<EmeaCargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", broker_ref AS "brokerRef" FROM qnm.emea_cargo_reserve WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaCargoReserve[]> {
    const { rows } = await this.pool.query<EmeaCargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", broker_ref AS "brokerRef" FROM qnm.emea_cargo_reserve WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaCargoReserve[]> {
    const { rows } = await this.pool.query<EmeaCargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", broker_ref AS "brokerRef" FROM qnm.emea_cargo_reserve WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea cargo reserve allocates before it reaches the ledger. */
export function isEmeaCargoReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve screens ahead of the audit cut-off. */
export function isEmeaCargoReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve flags when the vessel changes flag. */
export function isEmeaCargoReserveWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve recalculates for sanction screening. */
export function isEmeaCargoReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve archives after the broker amends the slip. */
export function isEmeaCargoReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve flags so finance can reconcile. */
export function isEmeaCargoReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

