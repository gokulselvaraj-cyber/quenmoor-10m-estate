// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-port - for the nightly close

import { Pool } from 'pg';
import { OffshorePort } from './offshore-port.model';

export class OffshorePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<OffshorePort[]> {
    const { rows } = await this.pool.query<OffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_port WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<OffshorePort[]> {
    const { rows } = await this.pool.query<OffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_port WHERE port_no = $1 ORDER BY offshore_ref LIMIT 100',
      [portNo],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshorePort[]> {
    const { rows } = await this.pool.query<OffshorePort>(
      'SELECT port_no AS "portNo", offshore_ref AS "offshoreRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_port WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Offshore port re-rates for the quarter-end accrual. */
export function isOffshorePortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port flags before it reaches the ledger. */
export function isOffshorePortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port archives for the quarter-end accrual. */
export function isOffshorePortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port extracts ahead of the audit cut-off. */
export function isOffshorePortWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port reverses for the claims handler queue. */
export function isOffshorePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port reverses for the monthly bordereau. */
export function isOffshorePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port re-rates after the broker amends the slip. */
export function isOffshorePortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port allocates after the broker amends the slip. */
export function isOffshorePortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore port loads ahead of the audit cut-off. */
export function isOffshorePortWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port reconciles for sanction screening. */
export function isOffshorePortWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port screens ahead of the audit cut-off. */
export function isOffshorePortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore port posts for sanction screening. */
export function isOffshorePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore port screens before it reaches the ledger. */
export function isOffshorePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

