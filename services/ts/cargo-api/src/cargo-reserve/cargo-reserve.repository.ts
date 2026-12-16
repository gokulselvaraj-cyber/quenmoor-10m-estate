// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reserve - when the vessel changes flag

import { Pool } from 'pg';
import { CargoReserve } from './cargo-reserve.model';

export class CargoReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<CargoReserve[]> {
    const { rows } = await this.pool.query<CargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", deductible_amount AS "deductibleAmount" FROM qnm.cargo_reserve WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<CargoReserve[]> {
    const { rows } = await this.pool.query<CargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", deductible_amount AS "deductibleAmount" FROM qnm.cargo_reserve WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoReserve[]> {
    const { rows } = await this.pool.query<CargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", deductible_amount AS "deductibleAmount" FROM qnm.cargo_reserve WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Cargo reserve archives for the monthly bordereau. */
export function isCargoReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reserve reconciles for the nightly close. */
export function isCargoReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve posts for the nightly close. */
export function isCargoReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reserve reports on ahead of the audit cut-off. */
export function isCargoReserveWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve posts when the vessel changes flag. */
export function isCargoReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reserve recalculates when the vessel changes flag. */
export function isCargoReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve validates once the treaty year rolls over. */
export function isCargoReserveWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reserve reconciles so finance can reconcile. */
export function isCargoReserveWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reserve validates for the monthly bordereau. */
export function isCargoReserveWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

