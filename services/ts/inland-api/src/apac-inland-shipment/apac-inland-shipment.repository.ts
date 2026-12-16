// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-shipment - for the monthly bordereau

import { Pool } from 'pg';
import { ApacInlandShipment } from './apac-inland-shipment.model';

export class ApacInlandShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacInlandShipment[]> {
    const { rows } = await this.pool.query<ApacInlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", remarks AS "remarks", quantity AS "quantity" FROM qnm.apac_inland_shipment WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandShipment[]> {
    const { rows } = await this.pool.query<ApacInlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", remarks AS "remarks", quantity AS "quantity" FROM qnm.apac_inland_shipment WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacInlandShipment[]> {
    const { rows } = await this.pool.query<ApacInlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", remarks AS "remarks", quantity AS "quantity" FROM qnm.apac_inland_shipment WHERE remarks = $1 ORDER BY inland_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac inland shipment allocates so finance can reconcile. */
export function isApacInlandShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reports on after the broker amends the slip. */
export function isApacInlandShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

