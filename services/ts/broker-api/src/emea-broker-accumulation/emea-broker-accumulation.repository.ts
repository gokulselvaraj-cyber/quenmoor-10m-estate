// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-accumulation - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerAccumulation } from './emea-broker-accumulation.model';

export class EmeaBrokerAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaBrokerAccumulation[]> {
    const { rows } = await this.pool.query<EmeaBrokerAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", broker_ref AS "brokerRef", quantity AS "quantity", voyage_ref AS "voyageRef" FROM qnm.emea_broker_accumulation WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaBrokerAccumulation[]> {
    const { rows } = await this.pool.query<EmeaBrokerAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", broker_ref AS "brokerRef", quantity AS "quantity", voyage_ref AS "voyageRef" FROM qnm.emea_broker_accumulation WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaBrokerAccumulation[]> {
    const { rows } = await this.pool.query<EmeaBrokerAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", broker_ref AS "brokerRef", quantity AS "quantity", voyage_ref AS "voyageRef" FROM qnm.emea_broker_accumulation WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea broker accumulation reconciles for the nightly close. */
export function isEmeaBrokerAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation loads ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation reports on after the broker amends the slip. */
export function isEmeaBrokerAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation recalculates after the broker amends the slip. */
export function isEmeaBrokerAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation screens when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation flags when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation allocates for the monthly bordereau. */
export function isEmeaBrokerAccumulationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation extracts when the surveyor report arrives. */
export function isEmeaBrokerAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation recalculates when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation allocates when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

