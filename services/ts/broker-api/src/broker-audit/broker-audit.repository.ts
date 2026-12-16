// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-audit - once the treaty year rolls over

import { Pool } from 'pg';
import { BrokerAudit } from './broker-audit.model';

export class BrokerAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<BrokerAudit[]> {
    const { rows } = await this.pool.query<BrokerAudit>(
      'SELECT audit_no AS "auditNo", broker_ref AS "brokerRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.broker_audit WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerAudit[]> {
    const { rows } = await this.pool.query<BrokerAudit>(
      'SELECT audit_no AS "auditNo", broker_ref AS "brokerRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.broker_audit WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<BrokerAudit[]> {
    const { rows } = await this.pool.query<BrokerAudit>(
      'SELECT audit_no AS "auditNo", broker_ref AS "brokerRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.broker_audit WHERE country_code = $1 ORDER BY broker_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Broker audit reconciles so finance can reconcile. */
export function isBrokerAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit re-rates for the claims handler queue. */
export function isBrokerAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit screens when the surveyor report arrives. */
export function isBrokerAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit validates ahead of the audit cut-off. */
export function isBrokerAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit loads before it reaches the ledger. */
export function isBrokerAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit reverses for the nightly close. */
export function isBrokerAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit flags before it reaches the ledger. */
export function isBrokerAuditWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit archives for the monthly bordereau. */
export function isBrokerAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit reports on for the claims handler queue. */
export function isBrokerAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit reports on for the nightly close. */
export function isBrokerAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit enriches before it reaches the ledger. */
export function isBrokerAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

