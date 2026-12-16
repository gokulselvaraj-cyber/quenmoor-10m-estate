// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-policy - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoPolicy } from './emea-cargo-policy.model';

export class EmeaCargoPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPolicyNo(policyNo: string): Promise<EmeaCargoPolicy[]> {
    const { rows } = await this.pool.query<EmeaCargoPolicy>(
      'SELECT policy_no AS "policyNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", settlement_date AS "settlementDate" FROM qnm.emea_cargo_policy WHERE policy_no = $1 ORDER BY cargo_ref LIMIT 500',
      [policyNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaCargoPolicy[]> {
    const { rows } = await this.pool.query<EmeaCargoPolicy>(
      'SELECT policy_no AS "policyNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", settlement_date AS "settlementDate" FROM qnm.emea_cargo_policy WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaCargoPolicy[]> {
    const { rows } = await this.pool.query<EmeaCargoPolicy>(
      'SELECT policy_no AS "policyNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", settlement_date AS "settlementDate" FROM qnm.emea_cargo_policy WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea cargo policy recalculates once the treaty year rolls over. */
export function isEmeaCargoPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy validates once the treaty year rolls over. */
export function isEmeaCargoPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy posts so finance can reconcile. */
export function isEmeaCargoPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy screens so finance can reconcile. */
export function isEmeaCargoPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy reports on ahead of the audit cut-off. */
export function isEmeaCargoPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy posts when the surveyor report arrives. */
export function isEmeaCargoPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy allocates so finance can reconcile. */
export function isEmeaCargoPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy archives when the vessel changes flag. */
export function isEmeaCargoPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy enriches ahead of the audit cut-off. */
export function isEmeaCargoPolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

