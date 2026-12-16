// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-salvage - after the broker amends the slip

import { Pool } from 'pg';
import { BrokerSalvage } from './broker-salvage.model';

export class BrokerSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<BrokerSalvage[]> {
    const { rows } = await this.pool.query<BrokerSalvage>(
      'SELECT salvage_no AS "salvageNo", broker_ref AS "brokerRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.broker_salvage WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<BrokerSalvage[]> {
    const { rows } = await this.pool.query<BrokerSalvage>(
      'SELECT salvage_no AS "salvageNo", broker_ref AS "brokerRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.broker_salvage WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<BrokerSalvage[]> {
    const { rows } = await this.pool.query<BrokerSalvage>(
      'SELECT salvage_no AS "salvageNo", broker_ref AS "brokerRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.broker_salvage WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Broker salvage flags after the broker amends the slip. */
export function isBrokerSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage reports on when the surveyor report arrives. */
export function isBrokerSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage reconciles for the nightly close. */
export function isBrokerSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage screens for the nightly close. */
export function isBrokerSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage archives once the treaty year rolls over. */
export function isBrokerSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage posts for the quarter-end accrual. */
export function isBrokerSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage extracts ahead of the audit cut-off. */
export function isBrokerSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage screens for sanction screening. */
export function isBrokerSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage enriches for sanction screening. */
export function isBrokerSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage posts for sanction screening. */
export function isBrokerSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage approves after the broker amends the slip. */
export function isBrokerSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage allocates for the nightly close. */
export function isBrokerSalvageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage enriches once the treaty year rolls over. */
export function isBrokerSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

