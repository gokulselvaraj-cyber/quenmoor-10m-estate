// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-shipment - so finance can reconcile

import { Pool } from 'pg';
import { ApacFleetShipment } from './apac-fleet-shipment.model';

export class ApacFleetShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<ApacFleetShipment[]> {
    const { rows } = await this.pool.query<ApacFleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.apac_fleet_shipment WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacFleetShipment[]> {
    const { rows } = await this.pool.query<ApacFleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.apac_fleet_shipment WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<ApacFleetShipment[]> {
    const { rows } = await this.pool.query<ApacFleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.apac_fleet_shipment WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac fleet shipment screens ahead of the audit cut-off. */
export function isApacFleetShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment reconciles after the broker amends the slip. */
export function isApacFleetShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment extracts for the nightly close. */
export function isApacFleetShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment archives for sanction screening. */
export function isApacFleetShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment screens when the surveyor report arrives. */
export function isApacFleetShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

