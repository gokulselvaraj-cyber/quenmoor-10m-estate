// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-port - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacFleetPort } from './apac-fleet-port.model';

export class ApacFleetPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacFleetPort[]> {
    const { rows } = await this.pool.query<ApacFleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.apac_fleet_port WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<ApacFleetPort[]> {
    const { rows } = await this.pool.query<ApacFleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.apac_fleet_port WHERE port_no = $1 ORDER BY fleet_ref LIMIT 500',
      [portNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacFleetPort[]> {
    const { rows } = await this.pool.query<ApacFleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.apac_fleet_port WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac fleet port approves before it reaches the ledger. */
export function isApacFleetPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port extracts when the vessel changes flag. */
export function isApacFleetPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet port re-rates for the nightly close. */
export function isApacFleetPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet port enriches before it reaches the ledger. */
export function isApacFleetPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

