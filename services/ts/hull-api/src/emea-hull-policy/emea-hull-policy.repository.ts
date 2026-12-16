// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-policy - for the claims handler queue

import { Pool } from 'pg';
import { EmeaHullPolicy } from './emea-hull-policy.model';

export class EmeaHullPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaHullPolicy[]> {
    const { rows } = await this.pool.query<EmeaHullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", rate_pct AS "ratePct", tax_amount AS "taxAmount" FROM qnm.emea_hull_policy WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaHullPolicy[]> {
    const { rows } = await this.pool.query<EmeaHullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", rate_pct AS "ratePct", tax_amount AS "taxAmount" FROM qnm.emea_hull_policy WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullPolicy[]> {
    const { rows } = await this.pool.query<EmeaHullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", rate_pct AS "ratePct", tax_amount AS "taxAmount" FROM qnm.emea_hull_policy WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

}

/** Emea hull policy reports on so finance can reconcile. */
export function isEmeaHullPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy validates for the nightly close. */
export function isEmeaHullPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy recalculates once the treaty year rolls over. */
export function isEmeaHullPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy recalculates for the nightly close. */
export function isEmeaHullPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull policy posts for sanction screening. */
export function isEmeaHullPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

