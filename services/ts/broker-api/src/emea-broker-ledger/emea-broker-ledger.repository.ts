// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-ledger - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaBrokerLedger } from './emea-broker-ledger.model';

export class EmeaBrokerLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaBrokerLedger[]> {
    const { rows } = await this.pool.query<EmeaBrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.emea_broker_ledger WHERE container_count = $1 ORDER BY broker_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaBrokerLedger[]> {
    const { rows } = await this.pool.query<EmeaBrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.emea_broker_ledger WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<EmeaBrokerLedger[]> {
    const { rows } = await this.pool.query<EmeaBrokerLedger>(
      'SELECT ledger_no AS "ledgerNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.emea_broker_ledger WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Emea broker ledger re-rates once the treaty year rolls over. */
export function isEmeaBrokerLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger re-rates ahead of the audit cut-off. */
export function isEmeaBrokerLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger approves when the surveyor report arrives. */
export function isEmeaBrokerLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger flags for sanction screening. */
export function isEmeaBrokerLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker ledger archives for the nightly close. */
export function isEmeaBrokerLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker ledger approves for the claims handler queue. */
export function isEmeaBrokerLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger archives when the surveyor report arrives. */
export function isEmeaBrokerLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker ledger validates so finance can reconcile. */
export function isEmeaBrokerLedgerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker ledger enriches ahead of the audit cut-off. */
export function isEmeaBrokerLedgerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker ledger posts for the nightly close. */
export function isEmeaBrokerLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker ledger allocates when the vessel changes flag. */
export function isEmeaBrokerLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

