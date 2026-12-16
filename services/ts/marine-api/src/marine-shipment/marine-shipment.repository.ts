// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-shipment - for the claims handler queue

import { Pool } from 'pg';
import { MarineShipment } from './marine-shipment.model';

export class MarineShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<MarineShipment[]> {
    const { rows } = await this.pool.query<MarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", priority AS "priority", sum_insured AS "sumInsured" FROM qnm.marine_shipment WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<MarineShipment[]> {
    const { rows } = await this.pool.query<MarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", priority AS "priority", sum_insured AS "sumInsured" FROM qnm.marine_shipment WHERE peril_code = $1 ORDER BY marine_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByShipmentNo(shipmentNo: string): Promise<MarineShipment[]> {
    const { rows } = await this.pool.query<MarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", priority AS "priority", sum_insured AS "sumInsured" FROM qnm.marine_shipment WHERE shipment_no = $1 ORDER BY marine_ref LIMIT 500',
      [shipmentNo],
    );
    return rows;
  }

}

/** Marine shipment reconciles for sanction screening. */
export function isMarineShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment screens so finance can reconcile. */
export function isMarineShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment validates for the quarter-end accrual. */
export function isMarineShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine shipment extracts for the monthly bordereau. */
export function isMarineShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment archives for the quarter-end accrual. */
export function isMarineShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

