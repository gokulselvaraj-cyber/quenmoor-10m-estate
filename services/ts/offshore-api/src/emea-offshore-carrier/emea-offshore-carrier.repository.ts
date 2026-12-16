// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-carrier - for the claims handler queue

import { Pool } from 'pg';
import { EmeaOffshoreCarrier } from './emea-offshore-carrier.model';

export class EmeaOffshoreCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreCarrier[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", line_count AS "lineCount" FROM qnm.emea_offshore_carrier WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaOffshoreCarrier[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", line_count AS "lineCount" FROM qnm.emea_offshore_carrier WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaOffshoreCarrier[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", line_count AS "lineCount" FROM qnm.emea_offshore_carrier WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Emea offshore carrier allocates for the claims handler queue. */
export function isEmeaOffshoreCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier validates when the surveyor report arrives. */
export function isEmeaOffshoreCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier extracts ahead of the audit cut-off. */
export function isEmeaOffshoreCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier loads before it reaches the ledger. */
export function isEmeaOffshoreCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

