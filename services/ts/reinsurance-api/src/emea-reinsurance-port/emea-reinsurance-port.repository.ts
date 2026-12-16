// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-port - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsurancePort } from './emea-reinsurance-port.model';

export class EmeaReinsurancePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsurancePort[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.emea_reinsurance_port WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<EmeaReinsurancePort[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.emea_reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaReinsurancePort[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePort>(
      'SELECT port_no AS "portNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.emea_reinsurance_port WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Emea reinsurance port approves before it reaches the ledger. */
export function isEmeaReinsurancePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port flags once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port validates for the claims handler queue. */
export function isEmeaReinsurancePortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port archives so finance can reconcile. */
export function isEmeaReinsurancePortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

