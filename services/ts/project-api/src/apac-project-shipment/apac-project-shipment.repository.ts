// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-shipment - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectShipment } from './apac-project-shipment.model';

export class ApacProjectShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacProjectShipment[]> {
    const { rows } = await this.pool.query<ApacProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.apac_project_shipment WHERE expiry_date = $1 ORDER BY project_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacProjectShipment[]> {
    const { rows } = await this.pool.query<ApacProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.apac_project_shipment WHERE net_amount = $1 ORDER BY project_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacProjectShipment[]> {
    const { rows } = await this.pool.query<ApacProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.apac_project_shipment WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac project shipment validates for the monthly bordereau. */
export function isApacProjectShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project shipment flags ahead of the audit cut-off. */
export function isApacProjectShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

