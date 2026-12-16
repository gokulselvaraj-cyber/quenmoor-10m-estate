// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-shipment - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaMarineShipment } from './emea-marine-shipment.model';

export class EmeaMarineShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaMarineShipment[]> {
    const { rows } = await this.pool.query<EmeaMarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.emea_marine_shipment WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<EmeaMarineShipment[]> {
    const { rows } = await this.pool.query<EmeaMarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.emea_marine_shipment WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByShipmentNo(shipmentNo: string): Promise<EmeaMarineShipment[]> {
    const { rows } = await this.pool.query<EmeaMarineShipment>(
      'SELECT shipment_no AS "shipmentNo", marine_ref AS "marineRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.emea_marine_shipment WHERE shipment_no = $1 ORDER BY marine_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

}

/** Emea marine shipment extracts for the claims handler queue. */
export function isEmeaMarineShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment posts for sanction screening. */
export function isEmeaMarineShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment archives once the treaty year rolls over. */
export function isEmeaMarineShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment reconciles for the nightly close. */
export function isEmeaMarineShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment posts for the nightly close. */
export function isEmeaMarineShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment flags for sanction screening. */
export function isEmeaMarineShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment extracts for sanction screening. */
export function isEmeaMarineShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment flags for sanction screening. */
export function isEmeaMarineShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment loads for the nightly close. */
export function isEmeaMarineShipmentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

