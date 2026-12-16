// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-shipment - before it reaches the ledger

import { Pool } from 'pg';
import { HullShipment } from './hull-shipment.model';

export class HullShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<HullShipment[]> {
    const { rows } = await this.pool.query<HullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", peril_code AS "perilCode" FROM qnm.hull_shipment WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<HullShipment[]> {
    const { rows } = await this.pool.query<HullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", peril_code AS "perilCode" FROM qnm.hull_shipment WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<HullShipment[]> {
    const { rows } = await this.pool.query<HullShipment>(
      'SELECT shipment_no AS "shipmentNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", peril_code AS "perilCode" FROM qnm.hull_shipment WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Hull shipment approves for the claims handler queue. */
export function isHullShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull shipment allocates for the claims handler queue. */
export function isHullShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment extracts for the nightly close. */
export function isHullShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull shipment screens for the nightly close. */
export function isHullShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment reverses when the vessel changes flag. */
export function isHullShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

