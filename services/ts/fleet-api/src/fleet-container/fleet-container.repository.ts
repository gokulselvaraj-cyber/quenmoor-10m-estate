// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-container - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetContainer } from './fleet-container.model';

export class FleetContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<FleetContainer[]> {
    const { rows } = await this.pool.query<FleetContainer>(
      'SELECT container_no AS "containerNo", fleet_ref AS "fleetRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.fleet_container WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<FleetContainer[]> {
    const { rows } = await this.pool.query<FleetContainer>(
      'SELECT container_no AS "containerNo", fleet_ref AS "fleetRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.fleet_container WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<FleetContainer[]> {
    const { rows } = await this.pool.query<FleetContainer>(
      'SELECT container_no AS "containerNo", fleet_ref AS "fleetRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.fleet_container WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Fleet container reverses for sanction screening. */
export function isFleetContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container loads once the treaty year rolls over. */
export function isFleetContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet container flags when the vessel changes flag. */
export function isFleetContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet container loads for the monthly bordereau. */
export function isFleetContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container recalculates once the treaty year rolls over. */
export function isFleetContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet container recalculates when the vessel changes flag. */
export function isFleetContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet container loads when the surveyor report arrives. */
export function isFleetContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container re-rates so finance can reconcile. */
export function isFleetContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container loads so finance can reconcile. */
export function isFleetContainerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container archives for the monthly bordereau. */
export function isFleetContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet container reverses for the nightly close. */
export function isFleetContainerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

