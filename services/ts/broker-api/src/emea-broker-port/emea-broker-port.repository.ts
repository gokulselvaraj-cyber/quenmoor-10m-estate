// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-port - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaBrokerPort } from './emea-broker-port.model';

export class EmeaBrokerPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaBrokerPort[]> {
    const { rows } = await this.pool.query<EmeaBrokerPort>(
      'SELECT port_no AS "portNo", broker_ref AS "brokerRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.emea_broker_port WHERE net_amount = $1 ORDER BY broker_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaBrokerPort[]> {
    const { rows } = await this.pool.query<EmeaBrokerPort>(
      'SELECT port_no AS "portNo", broker_ref AS "brokerRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.emea_broker_port WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<EmeaBrokerPort[]> {
    const { rows } = await this.pool.query<EmeaBrokerPort>(
      'SELECT port_no AS "portNo", broker_ref AS "brokerRef", insured_name AS "insuredName", reserve_amount AS "reserveAmount" FROM qnm.emea_broker_port WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Emea broker port recalculates before it reaches the ledger. */
export function isEmeaBrokerPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port archives for the monthly bordereau. */
export function isEmeaBrokerPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port approves ahead of the audit cut-off. */
export function isEmeaBrokerPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port reverses once the treaty year rolls over. */
export function isEmeaBrokerPortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port allocates for the claims handler queue. */
export function isEmeaBrokerPortWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker port allocates for sanction screening. */
export function isEmeaBrokerPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port extracts so finance can reconcile. */
export function isEmeaBrokerPortWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker port enriches after the broker amends the slip. */
export function isEmeaBrokerPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port recalculates for the quarter-end accrual. */
export function isEmeaBrokerPortWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

