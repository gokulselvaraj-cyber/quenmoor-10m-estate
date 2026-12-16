// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-port - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaFleetPort } from './emea-fleet-port.model';

export class EmeaFleetPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaFleetPort[]> {
    const { rows } = await this.pool.query<EmeaFleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", approved_flag AS "approvedFlag" FROM qnm.emea_fleet_port WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaFleetPort[]> {
    const { rows } = await this.pool.query<EmeaFleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", approved_flag AS "approvedFlag" FROM qnm.emea_fleet_port WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaFleetPort[]> {
    const { rows } = await this.pool.query<EmeaFleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", approved_flag AS "approvedFlag" FROM qnm.emea_fleet_port WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea fleet port flags so finance can reconcile. */
export function isEmeaFleetPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet port reverses when the vessel changes flag. */
export function isEmeaFleetPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet port extracts for the quarter-end accrual. */
export function isEmeaFleetPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port reports on before it reaches the ledger. */
export function isEmeaFleetPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port screens for the claims handler queue. */
export function isEmeaFleetPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port re-rates when the vessel changes flag. */
export function isEmeaFleetPortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet port approves for sanction screening. */
export function isEmeaFleetPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port approves once the treaty year rolls over. */
export function isEmeaFleetPortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port recalculates for the claims handler queue. */
export function isEmeaFleetPortWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port allocates when the surveyor report arrives. */
export function isEmeaFleetPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port flags for the claims handler queue. */
export function isEmeaFleetPortWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

