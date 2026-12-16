// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-container - before it reaches the ledger

import { Pool } from 'pg';
import { ApacBrokerContainer } from './apac-broker-container.model';

export class ApacBrokerContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacBrokerContainer[]> {
    const { rows } = await this.pool.query<ApacBrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_container WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacBrokerContainer[]> {
    const { rows } = await this.pool.query<ApacBrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_container WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerContainer[]> {
    const { rows } = await this.pool.query<ApacBrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_container WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac broker container reverses for the claims handler queue. */
export function isApacBrokerContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container approves for the quarter-end accrual. */
export function isApacBrokerContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container archives when the vessel changes flag. */
export function isApacBrokerContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container reverses so finance can reconcile. */
export function isApacBrokerContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container reconciles for the claims handler queue. */
export function isApacBrokerContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container flags after the broker amends the slip. */
export function isApacBrokerContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container loads ahead of the audit cut-off. */
export function isApacBrokerContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container archives when the surveyor report arrives. */
export function isApacBrokerContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container extracts for the nightly close. */
export function isApacBrokerContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container flags when the surveyor report arrives. */
export function isApacBrokerContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container reports on when the surveyor report arrives. */
export function isApacBrokerContainerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container screens for sanction screening. */
export function isApacBrokerContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container allocates for the monthly bordereau. */
export function isApacBrokerContainerWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

