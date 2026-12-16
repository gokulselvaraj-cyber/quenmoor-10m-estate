// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cession - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceCession } from './emea-reinsurance-cession.model';

export class EmeaReinsuranceCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaReinsuranceCession[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", port_of_discharge AS "portOfDischarge" FROM qnm.emea_reinsurance_cession WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaReinsuranceCession[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", port_of_discharge AS "portOfDischarge" FROM qnm.emea_reinsurance_cession WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaReinsuranceCession[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", port_of_discharge AS "portOfDischarge" FROM qnm.emea_reinsurance_cession WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea reinsurance cession flags once the treaty year rolls over. */
export function isEmeaReinsuranceCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession flags for sanction screening. */
export function isEmeaReinsuranceCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession archives for the monthly bordereau. */
export function isEmeaReinsuranceCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession extracts for the monthly bordereau. */
export function isEmeaReinsuranceCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession flags when the surveyor report arrives. */
export function isEmeaReinsuranceCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession enriches for sanction screening. */
export function isEmeaReinsuranceCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession archives when the vessel changes flag. */
export function isEmeaReinsuranceCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession enriches after the broker amends the slip. */
export function isEmeaReinsuranceCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession allocates once the treaty year rolls over. */
export function isEmeaReinsuranceCessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

