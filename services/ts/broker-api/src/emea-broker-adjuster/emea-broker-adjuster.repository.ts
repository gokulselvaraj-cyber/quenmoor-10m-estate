// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { EmeaBrokerAdjuster } from './emea-broker-adjuster.model';

export class EmeaBrokerAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerAdjuster[]> {
    const { rows } = await this.pool.query<EmeaBrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", net_amount AS "netAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_adjuster WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaBrokerAdjuster[]> {
    const { rows } = await this.pool.query<EmeaBrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", net_amount AS "netAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_adjuster WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaBrokerAdjuster[]> {
    const { rows } = await this.pool.query<EmeaBrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", net_amount AS "netAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_adjuster WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea broker adjuster enriches for the claims handler queue. */
export function isEmeaBrokerAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster flags once the treaty year rolls over. */
export function isEmeaBrokerAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster reports on when the surveyor report arrives. */
export function isEmeaBrokerAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster reconciles after the broker amends the slip. */
export function isEmeaBrokerAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster extracts for the nightly close. */
export function isEmeaBrokerAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster re-rates after the broker amends the slip. */
export function isEmeaBrokerAdjusterWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster enriches once the treaty year rolls over. */
export function isEmeaBrokerAdjusterWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster extracts for sanction screening. */
export function isEmeaBrokerAdjusterWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster enriches for sanction screening. */
export function isEmeaBrokerAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster allocates before it reaches the ledger. */
export function isEmeaBrokerAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster recalculates when the surveyor report arrives. */
export function isEmeaBrokerAdjusterWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

