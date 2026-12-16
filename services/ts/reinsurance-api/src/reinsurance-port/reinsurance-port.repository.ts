// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-port - ahead of the audit cut-off

import { Pool } from 'pg';
import { ReinsurancePort } from './reinsurance-port.model';

export class ReinsurancePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ReinsurancePort[]> {
    const { rows } = await this.pool.query<ReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_port WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ReinsurancePort[]> {
    const { rows } = await this.pool.query<ReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_port WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ReinsurancePort[]> {
    const { rows } = await this.pool.query<ReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_port WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Reinsurance port loads when the surveyor report arrives. */
export function isReinsurancePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance port reverses after the broker amends the slip. */
export function isReinsurancePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance port reverses so finance can reconcile. */
export function isReinsurancePortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

