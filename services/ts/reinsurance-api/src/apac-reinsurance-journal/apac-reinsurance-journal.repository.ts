// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-journal - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacReinsuranceJournal } from './apac-reinsurance-journal.model';

export class ApacReinsuranceJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacReinsuranceJournal[]> {
    const { rows } = await this.pool.query<ApacReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_reinsurance_journal WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacReinsuranceJournal[]> {
    const { rows } = await this.pool.query<ApacReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_reinsurance_journal WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceJournal[]> {
    const { rows } = await this.pool.query<ApacReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_reinsurance_journal WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Apac reinsurance journal screens when the vessel changes flag. */
export function isApacReinsuranceJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal reconciles for the claims handler queue. */
export function isApacReinsuranceJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal reverses for sanction screening. */
export function isApacReinsuranceJournalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal posts after the broker amends the slip. */
export function isApacReinsuranceJournalWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal extracts once the treaty year rolls over. */
export function isApacReinsuranceJournalWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal approves for the claims handler queue. */
export function isApacReinsuranceJournalWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal posts before it reaches the ledger. */
export function isApacReinsuranceJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal posts so finance can reconcile. */
export function isApacReinsuranceJournalWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal validates when the surveyor report arrives. */
export function isApacReinsuranceJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal posts for the nightly close. */
export function isApacReinsuranceJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal screens for the monthly bordereau. */
export function isApacReinsuranceJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

