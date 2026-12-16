// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-accumulation - when the vessel changes flag

import { Pool } from 'pg';
import { InlandAccumulation } from './inland-accumulation.model';

export class InlandAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<InlandAccumulation[]> {
    const { rows } = await this.pool.query<InlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.inland_accumulation WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<InlandAccumulation[]> {
    const { rows } = await this.pool.query<InlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.inland_accumulation WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<InlandAccumulation[]> {
    const { rows } = await this.pool.query<InlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.inland_accumulation WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Inland accumulation loads so finance can reconcile. */
export function isInlandAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation re-rates ahead of the audit cut-off. */
export function isInlandAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland accumulation validates once the treaty year rolls over. */
export function isInlandAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation allocates for the claims handler queue. */
export function isInlandAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation re-rates for the claims handler queue. */
export function isInlandAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation reports on for the nightly close. */
export function isInlandAccumulationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland accumulation re-rates for the claims handler queue. */
export function isInlandAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation recalculates once the treaty year rolls over. */
export function isInlandAccumulationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation allocates ahead of the audit cut-off. */
export function isInlandAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation reconciles for the nightly close. */
export function isInlandAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation loads when the surveyor report arrives. */
export function isInlandAccumulationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation enriches before it reaches the ledger. */
export function isInlandAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

