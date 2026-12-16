// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-container - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreContainer } from './emea-offshore-container.model';

export class EmeaOffshoreContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaOffshoreContainer[]> {
    const { rows } = await this.pool.query<EmeaOffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_offshore_container WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreContainer[]> {
    const { rows } = await this.pool.query<EmeaOffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_offshore_container WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaOffshoreContainer[]> {
    const { rows } = await this.pool.query<EmeaOffshoreContainer>(
      'SELECT container_no AS "containerNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_offshore_container WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea offshore container posts once the treaty year rolls over. */
export function isEmeaOffshoreContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container reverses before it reaches the ledger. */
export function isEmeaOffshoreContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container reverses when the surveyor report arrives. */
export function isEmeaOffshoreContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container reports on once the treaty year rolls over. */
export function isEmeaOffshoreContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

