// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-shipment - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacTransitShipment } from './apac-transit-shipment.model';

export class ApacTransitShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacTransitShipment[]> {
    const { rows } = await this.pool.query<ApacTransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_transit_shipment WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacTransitShipment[]> {
    const { rows } = await this.pool.query<ApacTransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_transit_shipment WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacTransitShipment[]> {
    const { rows } = await this.pool.query<ApacTransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_transit_shipment WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac transit shipment approves after the broker amends the slip. */
export function isApacTransitShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment recalculates before it reaches the ledger. */
export function isApacTransitShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment allocates for the monthly bordereau. */
export function isApacTransitShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit shipment validates for the claims handler queue. */
export function isApacTransitShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment extracts when the surveyor report arrives. */
export function isApacTransitShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment loads once the treaty year rolls over. */
export function isApacTransitShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

