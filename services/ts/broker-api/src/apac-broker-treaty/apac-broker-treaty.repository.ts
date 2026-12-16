// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-treaty - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerTreaty } from './apac-broker-treaty.model';

export class ApacBrokerTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacBrokerTreaty[]> {
    const { rows } = await this.pool.query<ApacBrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_treaty WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacBrokerTreaty[]> {
    const { rows } = await this.pool.query<ApacBrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_treaty WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerTreaty[]> {
    const { rows } = await this.pool.query<ApacBrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_treaty WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac broker treaty approves ahead of the audit cut-off. */
export function isApacBrokerTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty extracts ahead of the audit cut-off. */
export function isApacBrokerTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker treaty screens before it reaches the ledger. */
export function isApacBrokerTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty loads when the vessel changes flag. */
export function isApacBrokerTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty loads for sanction screening. */
export function isApacBrokerTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reports on for the monthly bordereau. */
export function isApacBrokerTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reports on so finance can reconcile. */
export function isApacBrokerTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker treaty screens for the nightly close. */
export function isApacBrokerTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker treaty extracts once the treaty year rolls over. */
export function isApacBrokerTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker treaty archives before it reaches the ledger. */
export function isApacBrokerTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reports on before it reaches the ledger. */
export function isApacBrokerTreatyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reconciles for the monthly bordereau. */
export function isApacBrokerTreatyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

