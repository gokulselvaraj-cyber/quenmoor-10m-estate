// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-journal - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitJournal } from './emea-transit-journal.model';

export class EmeaTransitJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaTransitJournal[]> {
    const { rows } = await this.pool.query<EmeaTransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.emea_transit_journal WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaTransitJournal[]> {
    const { rows } = await this.pool.query<EmeaTransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.emea_transit_journal WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaTransitJournal[]> {
    const { rows } = await this.pool.query<EmeaTransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.emea_transit_journal WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Emea transit journal loads for the nightly close. */
export function isEmeaTransitJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal allocates when the surveyor report arrives. */
export function isEmeaTransitJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal reverses for the claims handler queue. */
export function isEmeaTransitJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal screens once the treaty year rolls over. */
export function isEmeaTransitJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal posts when the vessel changes flag. */
export function isEmeaTransitJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal archives before it reaches the ledger. */
export function isEmeaTransitJournalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal validates for the monthly bordereau. */
export function isEmeaTransitJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal loads before it reaches the ledger. */
export function isEmeaTransitJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal allocates for the nightly close. */
export function isEmeaTransitJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal allocates ahead of the audit cut-off. */
export function isEmeaTransitJournalWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal recalculates ahead of the audit cut-off. */
export function isEmeaTransitJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

