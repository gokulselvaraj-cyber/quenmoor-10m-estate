// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-instalment - for the claims handler queue

import { Pool } from 'pg';
import { EmeaInlandInstalment } from './emea-inland-instalment.model';

export class EmeaInlandInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaInlandInstalment[]> {
    const { rows } = await this.pool.query<EmeaInlandInstalment>(
      'SELECT instalment_no AS "instalmentNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.emea_inland_instalment WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandInstalment[]> {
    const { rows } = await this.pool.query<EmeaInlandInstalment>(
      'SELECT instalment_no AS "instalmentNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.emea_inland_instalment WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandInstalment[]> {
    const { rows } = await this.pool.query<EmeaInlandInstalment>(
      'SELECT instalment_no AS "instalmentNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.emea_inland_instalment WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Emea inland instalment screens before it reaches the ledger. */
export function isEmeaInlandInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland instalment reports on after the broker amends the slip. */
export function isEmeaInlandInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

