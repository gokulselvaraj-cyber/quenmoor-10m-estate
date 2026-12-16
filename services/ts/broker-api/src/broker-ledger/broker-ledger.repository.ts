// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-ledger - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerLedger } from './broker-ledger.model';

export class BrokerLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<BrokerLedger[]> {
    const { rows } = await this.pool.query<BrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.broker_ledger WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<BrokerLedger[]> {
    const { rows } = await this.pool.query<BrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.broker_ledger WHERE ledger_no = $1 ORDER BY broker_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<BrokerLedger[]> {
    const { rows } = await this.pool.query<BrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.broker_ledger WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Broker ledger reports on for the nightly close. */
export function isBrokerLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger extracts for sanction screening. */
export function isBrokerLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger enriches after the broker amends the slip. */
export function isBrokerLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger loads after the broker amends the slip. */
export function isBrokerLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger enriches for the monthly bordereau. */
export function isBrokerLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger allocates when the surveyor report arrives. */
export function isBrokerLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger screens when the vessel changes flag. */
export function isBrokerLedgerWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger reconciles when the surveyor report arrives. */
export function isBrokerLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger extracts before it reaches the ledger. */
export function isBrokerLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger archives after the broker amends the slip. */
export function isBrokerLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger reconciles for the monthly bordereau. */
export function isBrokerLedgerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger approves when the vessel changes flag. */
export function isBrokerLedgerWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

