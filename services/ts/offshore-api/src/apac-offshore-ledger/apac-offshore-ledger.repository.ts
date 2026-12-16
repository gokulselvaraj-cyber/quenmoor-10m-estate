// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-ledger - for the claims handler queue

import { Pool } from 'pg';
import { ApacOffshoreLedger } from './apac-offshore-ledger.model';

export class ApacOffshoreLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreLedger[]> {
    const { rows } = await this.pool.query<ApacOffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", lien_flag AS "lienFlag" FROM qnm.apac_offshore_ledger WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacOffshoreLedger[]> {
    const { rows } = await this.pool.query<ApacOffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", lien_flag AS "lienFlag" FROM qnm.apac_offshore_ledger WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacOffshoreLedger[]> {
    const { rows } = await this.pool.query<ApacOffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", lien_flag AS "lienFlag" FROM qnm.apac_offshore_ledger WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Apac offshore ledger loads when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger reconciles when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger archives so finance can reconcile. */
export function isApacOffshoreLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger enriches when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger reports on when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger reports on for the nightly close. */
export function isApacOffshoreLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

