// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-settlement - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreSettlement } from './offshore-settlement.model';

export class OffshoreSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<OffshoreSettlement[]> {
    const { rows } = await this.pool.query<OffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.offshore_settlement WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreSettlement[]> {
    const { rows } = await this.pool.query<OffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.offshore_settlement WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<OffshoreSettlement[]> {
    const { rows } = await this.pool.query<OffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.offshore_settlement WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Offshore settlement validates for the nightly close. */
export function isOffshoreSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement recalculates ahead of the audit cut-off. */
export function isOffshoreSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

