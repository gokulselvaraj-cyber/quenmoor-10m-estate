// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-peril - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacBrokerPeril } from './apac-broker-peril.model';

export class ApacBrokerPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacBrokerPeril[]> {
    const { rows } = await this.pool.query<ApacBrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.apac_broker_peril WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerPeril[]> {
    const { rows } = await this.pool.query<ApacBrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.apac_broker_peril WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacBrokerPeril[]> {
    const { rows } = await this.pool.query<ApacBrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.apac_broker_peril WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Apac broker peril validates for the quarter-end accrual. */
export function isApacBrokerPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker peril re-rates ahead of the audit cut-off. */
export function isApacBrokerPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril posts for sanction screening. */
export function isApacBrokerPerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril flags when the surveyor report arrives. */
export function isApacBrokerPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril approves for sanction screening. */
export function isApacBrokerPerilWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

