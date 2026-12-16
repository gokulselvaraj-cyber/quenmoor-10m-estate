// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-voyage - after the broker amends the slip

import { Pool } from 'pg';
import { ApacFleetVoyage } from './apac-fleet-voyage.model';

export class ApacFleetVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacFleetVoyage[]> {
    const { rows } = await this.pool.query<ApacFleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.apac_fleet_voyage WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacFleetVoyage[]> {
    const { rows } = await this.pool.query<ApacFleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.apac_fleet_voyage WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacFleetVoyage[]> {
    const { rows } = await this.pool.query<ApacFleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.apac_fleet_voyage WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac fleet voyage reconciles for the claims handler queue. */
export function isApacFleetVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage reconciles for sanction screening. */
export function isApacFleetVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage reconciles ahead of the audit cut-off. */
export function isApacFleetVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet voyage posts for the monthly bordereau. */
export function isApacFleetVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

