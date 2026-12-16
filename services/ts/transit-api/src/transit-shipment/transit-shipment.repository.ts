// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-shipment - after the broker amends the slip

import { Pool } from 'pg';
import { TransitShipment } from './transit-shipment.model';

export class TransitShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<TransitShipment[]> {
    const { rows } = await this.pool.query<TransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.transit_shipment WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitShipment[]> {
    const { rows } = await this.pool.query<TransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.transit_shipment WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<TransitShipment[]> {
    const { rows } = await this.pool.query<TransitShipment>(
      'SELECT shipment_no AS "shipmentNo", transit_ref AS "transitRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.transit_shipment WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Transit shipment loads when the surveyor report arrives. */
export function isTransitShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment loads before it reaches the ledger. */
export function isTransitShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit shipment reconciles so finance can reconcile. */
export function isTransitShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment flags for the claims handler queue. */
export function isTransitShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

