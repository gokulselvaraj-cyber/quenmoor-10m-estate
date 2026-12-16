// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-carrier - when the vessel changes flag

import { Pool } from 'pg';
import { ApacFleetCarrier } from './apac-fleet-carrier.model';

export class ApacFleetCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacFleetCarrier[]> {
    const { rows } = await this.pool.query<ApacFleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", contact_email AS "contactEmail" FROM qnm.apac_fleet_carrier WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacFleetCarrier[]> {
    const { rows } = await this.pool.query<ApacFleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", contact_email AS "contactEmail" FROM qnm.apac_fleet_carrier WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<ApacFleetCarrier[]> {
    const { rows } = await this.pool.query<ApacFleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", contact_email AS "contactEmail" FROM qnm.apac_fleet_carrier WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac fleet carrier enriches ahead of the audit cut-off. */
export function isApacFleetCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier enriches so finance can reconcile. */
export function isApacFleetCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier validates for the claims handler queue. */
export function isApacFleetCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reverses when the surveyor report arrives. */
export function isApacFleetCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier archives for the monthly bordereau. */
export function isApacFleetCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

