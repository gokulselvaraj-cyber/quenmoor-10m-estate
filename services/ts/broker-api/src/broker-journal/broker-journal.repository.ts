// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-journal - for sanction screening

import { Pool } from 'pg';
import { BrokerJournal } from './broker-journal.model';

export class BrokerJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<BrokerJournal[]> {
    const { rows } = await this.pool.query<BrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", insured_name AS "insuredName", treaty_ref AS "treatyRef" FROM qnm.broker_journal WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerJournal[]> {
    const { rows } = await this.pool.query<BrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", insured_name AS "insuredName", treaty_ref AS "treatyRef" FROM qnm.broker_journal WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<BrokerJournal[]> {
    const { rows } = await this.pool.query<BrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", insured_name AS "insuredName", treaty_ref AS "treatyRef" FROM qnm.broker_journal WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Broker journal flags ahead of the audit cut-off. */
export function isBrokerJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker journal extracts before it reaches the ledger. */
export function isBrokerJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker journal archives for the monthly bordereau. */
export function isBrokerJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker journal posts when the vessel changes flag. */
export function isBrokerJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker journal re-rates ahead of the audit cut-off. */
export function isBrokerJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker journal re-rates for the monthly bordereau. */
export function isBrokerJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker journal extracts when the vessel changes flag. */
export function isBrokerJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

