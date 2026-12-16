// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-salvage - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaInlandSalvage } from './emea-inland-salvage.model';

export class EmeaInlandSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandSalvage[]> {
    const { rows } = await this.pool.query<EmeaInlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", created_ts AS "createdTs" FROM qnm.emea_inland_salvage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaInlandSalvage[]> {
    const { rows } = await this.pool.query<EmeaInlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", created_ts AS "createdTs" FROM qnm.emea_inland_salvage WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaInlandSalvage[]> {
    const { rows } = await this.pool.query<EmeaInlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", created_ts AS "createdTs" FROM qnm.emea_inland_salvage WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea inland salvage allocates ahead of the audit cut-off. */
export function isEmeaInlandSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage flags before it reaches the ledger. */
export function isEmeaInlandSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reverses for the nightly close. */
export function isEmeaInlandSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage flags before it reaches the ledger. */
export function isEmeaInlandSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage validates ahead of the audit cut-off. */
export function isEmeaInlandSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage approves once the treaty year rolls over. */
export function isEmeaInlandSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reconciles once the treaty year rolls over. */
export function isEmeaInlandSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage extracts when the surveyor report arrives. */
export function isEmeaInlandSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

