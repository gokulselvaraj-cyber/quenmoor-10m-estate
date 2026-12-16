// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-shipment - for sanction screening

import { Pool } from 'pg';
import { EmeaFleetShipment } from './emea-fleet-shipment.model';

export class EmeaFleetShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetShipment[]> {
    const { rows } = await this.pool.query<EmeaFleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", remarks AS "remarks" FROM qnm.emea_fleet_shipment WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByFleetRef2(fleetRef: string): Promise<EmeaFleetShipment[]> {
    const { rows } = await this.pool.query<EmeaFleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", remarks AS "remarks" FROM qnm.emea_fleet_shipment WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetShipment[]> {
    const { rows } = await this.pool.query<EmeaFleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", remarks AS "remarks" FROM qnm.emea_fleet_shipment WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea fleet shipment re-rates ahead of the audit cut-off. */
export function isEmeaFleetShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment recalculates for the nightly close. */
export function isEmeaFleetShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment reverses after the broker amends the slip. */
export function isEmeaFleetShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment loads for the quarter-end accrual. */
export function isEmeaFleetShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

