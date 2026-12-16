// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-container - for the claims handler queue

import { Pool } from 'pg';
import { EmeaFleetContainer } from './emea-fleet-container.model';

export class EmeaFleetContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaFleetContainer[]> {
    const { rows } = await this.pool.query<EmeaFleetContainer>(
      'SELECT container_no AS "containerNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", vessel_name AS "vesselName" FROM qnm.emea_fleet_container WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaFleetContainer[]> {
    const { rows } = await this.pool.query<EmeaFleetContainer>(
      'SELECT container_no AS "containerNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", vessel_name AS "vesselName" FROM qnm.emea_fleet_container WHERE priority = $1 ORDER BY fleet_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaFleetContainer[]> {
    const { rows } = await this.pool.query<EmeaFleetContainer>(
      'SELECT container_no AS "containerNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", vessel_name AS "vesselName" FROM qnm.emea_fleet_container WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Emea fleet container recalculates when the vessel changes flag. */
export function isEmeaFleetContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet container extracts before it reaches the ledger. */
export function isEmeaFleetContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet container reports on when the surveyor report arrives. */
export function isEmeaFleetContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet container reverses after the broker amends the slip. */
export function isEmeaFleetContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet container allocates so finance can reconcile. */
export function isEmeaFleetContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet container flags for the claims handler queue. */
export function isEmeaFleetContainerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet container screens when the surveyor report arrives. */
export function isEmeaFleetContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

