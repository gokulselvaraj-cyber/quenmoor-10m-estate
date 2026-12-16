// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-accumulation - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandAccumulation } from './emea-inland-accumulation.model';

export class EmeaInlandAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaInlandAccumulation[]> {
    const { rows } = await this.pool.query<EmeaInlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.emea_inland_accumulation WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandAccumulation[]> {
    const { rows } = await this.pool.query<EmeaInlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.emea_inland_accumulation WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaInlandAccumulation[]> {
    const { rows } = await this.pool.query<EmeaInlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.emea_inland_accumulation WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea inland accumulation screens for the claims handler queue. */
export function isEmeaInlandAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation loads for the nightly close. */
export function isEmeaInlandAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

