// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-depot - once the treaty year rolls over

import { Pool } from 'pg';
import { BrokerDepot } from './broker-depot.model';

export class BrokerDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByDepotNo(depotNo: string): Promise<BrokerDepot[]> {
    const { rows } = await this.pool.query<BrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", approved_flag AS "approvedFlag" FROM qnm.broker_depot WHERE depot_no = $1 ORDER BY broker_ref LIMIT 500',
      [depotNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<BrokerDepot[]> {
    const { rows } = await this.pool.query<BrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", approved_flag AS "approvedFlag" FROM qnm.broker_depot WHERE effective_date = $1 ORDER BY broker_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<BrokerDepot[]> {
    const { rows } = await this.pool.query<BrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", approved_flag AS "approvedFlag" FROM qnm.broker_depot WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Broker depot reverses after the broker amends the slip. */
export function isBrokerDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot reports on after the broker amends the slip. */
export function isBrokerDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

