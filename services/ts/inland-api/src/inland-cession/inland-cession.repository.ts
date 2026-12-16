// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-cession - once the treaty year rolls over

import { Pool } from 'pg';
import { InlandCession } from './inland-cession.model';

export class InlandCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<InlandCession[]> {
    const { rows } = await this.pool.query<InlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.inland_cession WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<InlandCession[]> {
    const { rows } = await this.pool.query<InlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.inland_cession WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<InlandCession[]> {
    const { rows } = await this.pool.query<InlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", status_code AS "statusCode" FROM qnm.inland_cession WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Inland cession loads for sanction screening. */
export function isInlandCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cession approves once the treaty year rolls over. */
export function isInlandCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cession recalculates after the broker amends the slip. */
export function isInlandCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cession re-rates for the nightly close. */
export function isInlandCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cession approves for the nightly close. */
export function isInlandCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cession screens after the broker amends the slip. */
export function isInlandCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cession reverses for the nightly close. */
export function isInlandCessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cession screens once the treaty year rolls over. */
export function isInlandCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

