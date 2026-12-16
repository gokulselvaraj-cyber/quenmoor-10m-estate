// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-container - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerContainer } from './emea-broker-container.model';

export class EmeaBrokerContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerContainer[]> {
    const { rows } = await this.pool.query<EmeaBrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", voyage_ref AS "voyageRef" FROM qnm.emea_broker_container WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaBrokerContainer[]> {
    const { rows } = await this.pool.query<EmeaBrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", voyage_ref AS "voyageRef" FROM qnm.emea_broker_container WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerContainer[]> {
    const { rows } = await this.pool.query<EmeaBrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", voyage_ref AS "voyageRef" FROM qnm.emea_broker_container WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea broker container re-rates for sanction screening. */
export function isEmeaBrokerContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container enriches for the monthly bordereau. */
export function isEmeaBrokerContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container extracts for the claims handler queue. */
export function isEmeaBrokerContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker container enriches before it reaches the ledger. */
export function isEmeaBrokerContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container screens when the surveyor report arrives. */
export function isEmeaBrokerContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container flags for the monthly bordereau. */
export function isEmeaBrokerContainerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container extracts for the monthly bordereau. */
export function isEmeaBrokerContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker container recalculates for the quarter-end accrual. */
export function isEmeaBrokerContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container recalculates after the broker amends the slip. */
export function isEmeaBrokerContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker container extracts before it reaches the ledger. */
export function isEmeaBrokerContainerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

