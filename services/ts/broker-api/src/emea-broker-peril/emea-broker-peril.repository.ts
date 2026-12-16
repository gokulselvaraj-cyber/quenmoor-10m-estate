// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-peril - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerPeril } from './emea-broker-peril.model';

export class EmeaBrokerPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaBrokerPeril[]> {
    const { rows } = await this.pool.query<EmeaBrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_broker_peril WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerPeril[]> {
    const { rows } = await this.pool.query<EmeaBrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_broker_peril WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaBrokerPeril[]> {
    const { rows } = await this.pool.query<EmeaBrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_broker_peril WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea broker peril reconciles for the monthly bordereau. */
export function isEmeaBrokerPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril approves for the nightly close. */
export function isEmeaBrokerPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril enriches when the surveyor report arrives. */
export function isEmeaBrokerPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril extracts ahead of the audit cut-off. */
export function isEmeaBrokerPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril reverses for the nightly close. */
export function isEmeaBrokerPerilWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril reports on for the quarter-end accrual. */
export function isEmeaBrokerPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril enriches once the treaty year rolls over. */
export function isEmeaBrokerPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril loads for the monthly bordereau. */
export function isEmeaBrokerPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril flags for the claims handler queue. */
export function isEmeaBrokerPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

