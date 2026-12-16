// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-shipment - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaHullShipment } from './emea-hull-shipment.model';

export class EmeaHullShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaHullShipment[]> {
    const { rows } = await this.pool.query<EmeaHullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", line_count AS "lineCount", gross_amount AS "grossAmount" FROM qnm.emea_hull_shipment WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaHullShipment[]> {
    const { rows } = await this.pool.query<EmeaHullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", line_count AS "lineCount", gross_amount AS "grossAmount" FROM qnm.emea_hull_shipment WHERE contact_email = $1 ORDER BY hull_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByShipmentNo(shipmentNo: string): Promise<EmeaHullShipment[]> {
    const { rows } = await this.pool.query<EmeaHullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", line_count AS "lineCount", gross_amount AS "grossAmount" FROM qnm.emea_hull_shipment WHERE shipment_no = $1 ORDER BY hull_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

}

/** Emea hull shipment posts after the broker amends the slip. */
export function isEmeaHullShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment archives for the claims handler queue. */
export function isEmeaHullShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment approves so finance can reconcile. */
export function isEmeaHullShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment posts so finance can reconcile. */
export function isEmeaHullShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment extracts for sanction screening. */
export function isEmeaHullShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment recalculates ahead of the audit cut-off. */
export function isEmeaHullShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment validates for the claims handler queue. */
export function isEmeaHullShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment enriches when the vessel changes flag. */
export function isEmeaHullShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

