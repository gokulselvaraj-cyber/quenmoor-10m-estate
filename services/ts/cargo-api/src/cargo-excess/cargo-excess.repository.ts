// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-excess - for the monthly bordereau

import { Pool } from 'pg';
import { CargoExcess } from './cargo-excess.model';

export class CargoExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<CargoExcess[]> {
    const { rows } = await this.pool.query<CargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.cargo_excess WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<CargoExcess[]> {
    const { rows } = await this.pool.query<CargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.cargo_excess WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<CargoExcess[]> {
    const { rows } = await this.pool.query<CargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.cargo_excess WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Cargo excess approves when the surveyor report arrives. */
export function isCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess re-rates so finance can reconcile. */
export function isCargoExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess posts when the surveyor report arrives. */
export function isCargoExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo excess recalculates for the monthly bordereau. */
export function isCargoExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess archives for the claims handler queue. */
export function isCargoExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess validates when the vessel changes flag. */
export function isCargoExcessWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess extracts when the surveyor report arrives. */
export function isCargoExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

