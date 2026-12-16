// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-treaty - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaOffshoreTreaty } from './emea-offshore-treaty.model';

export class EmeaOffshoreTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyNo(treatyNo: string): Promise<EmeaOffshoreTreaty[]> {
    const { rows } = await this.pool.query<EmeaOffshoreTreaty>(
      'SELECT treaty_no AS "treatyNo", offshore_ref AS "offshoreRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.emea_offshore_treaty WHERE treaty_no = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaOffshoreTreaty[]> {
    const { rows } = await this.pool.query<EmeaOffshoreTreaty>(
      'SELECT treaty_no AS "treatyNo", offshore_ref AS "offshoreRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.emea_offshore_treaty WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreTreaty[]> {
    const { rows } = await this.pool.query<EmeaOffshoreTreaty>(
      'SELECT treaty_no AS "treatyNo", offshore_ref AS "offshoreRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.emea_offshore_treaty WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore treaty approves for the monthly bordereau. */
export function isEmeaOffshoreTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty validates once the treaty year rolls over. */
export function isEmeaOffshoreTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty re-rates for sanction screening. */
export function isEmeaOffshoreTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty allocates for sanction screening. */
export function isEmeaOffshoreTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty loads for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty allocates for sanction screening. */
export function isEmeaOffshoreTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty recalculates so finance can reconcile. */
export function isEmeaOffshoreTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty archives once the treaty year rolls over. */
export function isEmeaOffshoreTreatyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty validates when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty validates so finance can reconcile. */
export function isEmeaOffshoreTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty extracts for the nightly close. */
export function isEmeaOffshoreTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty allocates before it reaches the ledger. */
export function isEmeaOffshoreTreatyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

