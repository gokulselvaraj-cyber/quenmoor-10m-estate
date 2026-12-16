// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-commission - for the claims handler queue

import { Pool } from 'pg';
import { EmeaOffshoreCommission } from './emea-offshore-commission.model';

export class EmeaOffshoreCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaOffshoreCommission[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", net_amount AS "netAmount" FROM qnm.emea_offshore_commission WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByCommissionNo(commissionNo: string): Promise<EmeaOffshoreCommission[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", net_amount AS "netAmount" FROM qnm.emea_offshore_commission WHERE commission_no = $1 ORDER BY offshore_ref LIMIT 100',
      [commissionNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaOffshoreCommission[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", net_amount AS "netAmount" FROM qnm.emea_offshore_commission WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea offshore commission reconciles before it reaches the ledger. */
export function isEmeaOffshoreCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore commission archives ahead of the audit cut-off. */
export function isEmeaOffshoreCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore commission extracts when the vessel changes flag. */
export function isEmeaOffshoreCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission reports on for the claims handler queue. */
export function isEmeaOffshoreCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore commission archives before it reaches the ledger. */
export function isEmeaOffshoreCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

