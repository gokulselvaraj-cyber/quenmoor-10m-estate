// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-settlement - for the nightly close

import { Pool } from 'pg';
import { ApacOffshoreSettlement } from './apac-offshore-settlement.model';

export class ApacOffshoreSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacOffshoreSettlement[]> {
    const { rows } = await this.pool.query<ApacOffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.apac_offshore_settlement WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacOffshoreSettlement[]> {
    const { rows } = await this.pool.query<ApacOffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.apac_offshore_settlement WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacOffshoreSettlement[]> {
    const { rows } = await this.pool.query<ApacOffshoreSettlement>(
      'SELECT settlement_no AS "settlementNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.apac_offshore_settlement WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac offshore settlement approves for the nightly close. */
export function isApacOffshoreSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement validates for the claims handler queue. */
export function isApacOffshoreSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement reverses for the quarter-end accrual. */
export function isApacOffshoreSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement loads so finance can reconcile. */
export function isApacOffshoreSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement archives for the nightly close. */
export function isApacOffshoreSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement archives so finance can reconcile. */
export function isApacOffshoreSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement screens when the vessel changes flag. */
export function isApacOffshoreSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement allocates for the nightly close. */
export function isApacOffshoreSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement reverses for the quarter-end accrual. */
export function isApacOffshoreSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement flags ahead of the audit cut-off. */
export function isApacOffshoreSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

