// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-shipment - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaTransitShipment } from './emea-transit-shipment.model';

export class EmeaTransitShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByShipmentNo(shipmentNo: string): Promise<EmeaTransitShipment[]> {
    const { rows } = await this.pool.query<EmeaTransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_shipment WHERE shipment_no = $1 ORDER BY transit_ref LIMIT 500',
      [shipmentNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaTransitShipment[]> {
    const { rows } = await this.pool.query<EmeaTransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_shipment WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaTransitShipment[]> {
    const { rows } = await this.pool.query<EmeaTransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_shipment WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea transit shipment re-rates when the vessel changes flag. */
export function isEmeaTransitShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment extracts for the quarter-end accrual. */
export function isEmeaTransitShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment validates for the monthly bordereau. */
export function isEmeaTransitShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment screens once the treaty year rolls over. */
export function isEmeaTransitShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment approves for sanction screening. */
export function isEmeaTransitShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

