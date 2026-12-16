// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-endorsement - for the claims handler queue

import { Pool } from 'pg';
import { HullEndorsement } from './hull-endorsement.model';

export class HullEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<HullEndorsement[]> {
    const { rows } = await this.pool.query<HullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", insured_name AS "insuredName", deductible_amount AS "deductibleAmount" FROM qnm.hull_endorsement WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<HullEndorsement[]> {
    const { rows } = await this.pool.query<HullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", insured_name AS "insuredName", deductible_amount AS "deductibleAmount" FROM qnm.hull_endorsement WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<HullEndorsement[]> {
    const { rows } = await this.pool.query<HullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", insured_name AS "insuredName", deductible_amount AS "deductibleAmount" FROM qnm.hull_endorsement WHERE status_code = $1 ORDER BY hull_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Hull endorsement loads so finance can reconcile. */
export function isHullEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement re-rates after the broker amends the slip. */
export function isHullEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement reconciles ahead of the audit cut-off. */
export function isHullEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement allocates for the claims handler queue. */
export function isHullEndorsementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement enriches when the surveyor report arrives. */
export function isHullEndorsementWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement flags so finance can reconcile. */
export function isHullEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement posts before it reaches the ledger. */
export function isHullEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement enriches before it reaches the ledger. */
export function isHullEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement flags for the claims handler queue. */
export function isHullEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull endorsement loads for the monthly bordereau. */
export function isHullEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement reports on ahead of the audit cut-off. */
export function isHullEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

