// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-shipment - before it reaches the ledger

import { Pool } from 'pg';
import { ApacMarineShipment } from './apac-marine-shipment.model';

export class ApacMarineShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByShipmentNo(shipmentNo: string): Promise<ApacMarineShipment[]> {
    const { rows } = await this.pool.query<ApacMarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.apac_marine_shipment WHERE shipment_no = $1 ORDER BY marine_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacMarineShipment[]> {
    const { rows } = await this.pool.query<ApacMarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.apac_marine_shipment WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<ApacMarineShipment[]> {
    const { rows } = await this.pool.query<ApacMarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.apac_marine_shipment WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

}

/** Apac marine shipment screens for sanction screening. */
export function isApacMarineShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reconciles before it reaches the ledger. */
export function isApacMarineShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine shipment posts when the surveyor report arrives. */
export function isApacMarineShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reports on when the vessel changes flag. */
export function isApacMarineShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment re-rates for the quarter-end accrual. */
export function isApacMarineShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine shipment flags when the vessel changes flag. */
export function isApacMarineShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reports on for the quarter-end accrual. */
export function isApacMarineShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reconciles for the monthly bordereau. */
export function isApacMarineShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment screens for the monthly bordereau. */
export function isApacMarineShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

