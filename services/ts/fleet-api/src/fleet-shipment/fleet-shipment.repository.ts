// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-shipment - for sanction screening

import { Pool } from 'pg';
import { FleetShipment } from './fleet-shipment.model';

export class FleetShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<FleetShipment[]> {
    const { rows } = await this.pool.query<FleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.fleet_shipment WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<FleetShipment[]> {
    const { rows } = await this.pool.query<FleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.fleet_shipment WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<FleetShipment[]> {
    const { rows } = await this.pool.query<FleetShipment>(
      'SELECT shipment_no AS "shipmentNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.fleet_shipment WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Fleet shipment validates once the treaty year rolls over. */
export function isFleetShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment loads so finance can reconcile. */
export function isFleetShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment archives when the surveyor report arrives. */
export function isFleetShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment reverses for the nightly close. */
export function isFleetShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment loads ahead of the audit cut-off. */
export function isFleetShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

