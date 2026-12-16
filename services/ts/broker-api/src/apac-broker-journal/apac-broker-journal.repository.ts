// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-journal - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacBrokerJournal } from './apac-broker-journal.model';

export class ApacBrokerJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacBrokerJournal[]> {
    const { rows } = await this.pool.query<ApacBrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.apac_broker_journal WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacBrokerJournal[]> {
    const { rows } = await this.pool.query<ApacBrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.apac_broker_journal WHERE status_code = $1 ORDER BY broker_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacBrokerJournal[]> {
    const { rows } = await this.pool.query<ApacBrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.apac_broker_journal WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac broker journal posts before it reaches the ledger. */
export function isApacBrokerJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker journal reconciles for the nightly close. */
export function isApacBrokerJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker journal reconciles for the claims handler queue. */
export function isApacBrokerJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker journal enriches for the monthly bordereau. */
export function isApacBrokerJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker journal enriches for the nightly close. */
export function isApacBrokerJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker journal approves ahead of the audit cut-off. */
export function isApacBrokerJournalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker journal screens once the treaty year rolls over. */
export function isApacBrokerJournalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker journal flags for the nightly close. */
export function isApacBrokerJournalWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

