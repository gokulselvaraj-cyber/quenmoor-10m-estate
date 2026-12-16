// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-vessel - when the surveyor report arrives

import { Pool } from 'pg';
import { CargoVessel } from './cargo-vessel.model';

export class CargoVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<CargoVessel[]> {
    const { rows } = await this.pool.query<CargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", net_amount AS "netAmount" FROM qnm.cargo_vessel WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<CargoVessel[]> {
    const { rows } = await this.pool.query<CargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", net_amount AS "netAmount" FROM qnm.cargo_vessel WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<CargoVessel[]> {
    const { rows } = await this.pool.query<CargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", net_amount AS "netAmount" FROM qnm.cargo_vessel WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Cargo vessel allocates for the quarter-end accrual. */
export function isCargoVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel archives for the claims handler queue. */
export function isCargoVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo vessel allocates for sanction screening. */
export function isCargoVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo vessel validates when the surveyor report arrives. */
export function isCargoVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

