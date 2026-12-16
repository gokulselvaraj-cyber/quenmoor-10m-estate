// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-lineslip - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectLineslip } from './emea-project-lineslip.model';

export class EmeaProjectLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaProjectLineslip[]> {
    const { rows } = await this.pool.query<EmeaProjectLineslip>(
      'SELECT lineslip_no AS "lineslipNo", project_ref AS "projectRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_project_lineslip WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaProjectLineslip[]> {
    const { rows } = await this.pool.query<EmeaProjectLineslip>(
      'SELECT lineslip_no AS "lineslipNo", project_ref AS "projectRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_project_lineslip WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectLineslip[]> {
    const { rows } = await this.pool.query<EmeaProjectLineslip>(
      'SELECT lineslip_no AS "lineslipNo", project_ref AS "projectRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_project_lineslip WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project lineslip loads so finance can reconcile. */
export function isEmeaProjectLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip screens once the treaty year rolls over. */
export function isEmeaProjectLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip approves once the treaty year rolls over. */
export function isEmeaProjectLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip loads before it reaches the ledger. */
export function isEmeaProjectLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip extracts before it reaches the ledger. */
export function isEmeaProjectLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip enriches for the monthly bordereau. */
export function isEmeaProjectLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip validates for the monthly bordereau. */
export function isEmeaProjectLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip posts when the vessel changes flag. */
export function isEmeaProjectLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip posts for sanction screening. */
export function isEmeaProjectLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip recalculates after the broker amends the slip. */
export function isEmeaProjectLineslipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project lineslip reports on once the treaty year rolls over. */
export function isEmeaProjectLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

