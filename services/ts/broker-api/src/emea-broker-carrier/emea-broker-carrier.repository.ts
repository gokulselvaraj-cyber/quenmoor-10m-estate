// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-carrier - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerCarrier } from './emea-broker-carrier.model';

export class EmeaBrokerCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaBrokerCarrier[]> {
    const { rows } = await this.pool.query<EmeaBrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.emea_broker_carrier WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaBrokerCarrier[]> {
    const { rows } = await this.pool.query<EmeaBrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.emea_broker_carrier WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerCarrier[]> {
    const { rows } = await this.pool.query<EmeaBrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.emea_broker_carrier WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea broker carrier reports on when the surveyor report arrives. */
export function isEmeaBrokerCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier flags before it reaches the ledger. */
export function isEmeaBrokerCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates after the broker amends the slip. */
export function isEmeaBrokerCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier archives ahead of the audit cut-off. */
export function isEmeaBrokerCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

