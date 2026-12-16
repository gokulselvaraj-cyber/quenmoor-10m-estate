// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-port - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullPort } from './emea-hull-port.model';

export class EmeaHullPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortNo(portNo: string): Promise<EmeaHullPort[]> {
    const { rows } = await this.pool.query<EmeaHullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", container_count AS "containerCount" FROM qnm.emea_hull_port WHERE port_no = $1 ORDER BY hull_ref LIMIT 100',
      [portNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaHullPort[]> {
    const { rows } = await this.pool.query<EmeaHullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", container_count AS "containerCount" FROM qnm.emea_hull_port WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaHullPort[]> {
    const { rows } = await this.pool.query<EmeaHullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", container_count AS "containerCount" FROM qnm.emea_hull_port WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea hull port reconciles before it reaches the ledger. */
export function isEmeaHullPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

