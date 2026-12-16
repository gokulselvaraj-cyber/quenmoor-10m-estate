// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-shipment - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceShipment } from './emea-reinsurance-shipment.model';

export class EmeaReinsuranceShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByShipmentNo(shipmentNo: string): Promise<EmeaReinsuranceShipment[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.emea_reinsurance_shipment WHERE shipment_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [shipmentNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaReinsuranceShipment[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.emea_reinsurance_shipment WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaReinsuranceShipment[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceShipment>(
      'SELECT shipment_no AS "shipmentNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.emea_reinsurance_shipment WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea reinsurance shipment approves for the quarter-end accrual. */
export function isEmeaReinsuranceShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment archives for the quarter-end accrual. */
export function isEmeaReinsuranceShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment flags when the vessel changes flag. */
export function isEmeaReinsuranceShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment archives for sanction screening. */
export function isEmeaReinsuranceShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment screens so finance can reconcile. */
export function isEmeaReinsuranceShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment flags once the treaty year rolls over. */
export function isEmeaReinsuranceShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment reports on for the claims handler queue. */
export function isEmeaReinsuranceShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

