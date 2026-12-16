// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-endorsement - for sanction screening

import { Pool } from 'pg';
import { EmeaProjectEndorsement } from './emea-project-endorsement.model';

export class EmeaProjectEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaProjectEndorsement[]> {
    const { rows } = await this.pool.query<EmeaProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", priority AS "priority", remarks AS "remarks" FROM qnm.emea_project_endorsement WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaProjectEndorsement[]> {
    const { rows } = await this.pool.query<EmeaProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", priority AS "priority", remarks AS "remarks" FROM qnm.emea_project_endorsement WHERE quantity = $1 ORDER BY project_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaProjectEndorsement[]> {
    const { rows } = await this.pool.query<EmeaProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", priority AS "priority", remarks AS "remarks" FROM qnm.emea_project_endorsement WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Emea project endorsement allocates ahead of the audit cut-off. */
export function isEmeaProjectEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project endorsement flags when the vessel changes flag. */
export function isEmeaProjectEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement loads so finance can reconcile. */
export function isEmeaProjectEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement reverses when the surveyor report arrives. */
export function isEmeaProjectEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement enriches for the nightly close. */
export function isEmeaProjectEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement enriches for the nightly close. */
export function isEmeaProjectEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project endorsement validates for the claims handler queue. */
export function isEmeaProjectEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement re-rates after the broker amends the slip. */
export function isEmeaProjectEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement reverses for sanction screening. */
export function isEmeaProjectEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement reports on before it reaches the ledger. */
export function isEmeaProjectEndorsementWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

