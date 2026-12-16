// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-endorsement - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaBrokerEndorsement } from './emea-broker-endorsement.model';

export class EmeaBrokerEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerEndorsement[]> {
    const { rows } = await this.pool.query<EmeaBrokerEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", container_count AS "containerCount" FROM qnm.emea_broker_endorsement WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByEndorsementNo(endorsementNo: string): Promise<EmeaBrokerEndorsement[]> {
    const { rows } = await this.pool.query<EmeaBrokerEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", container_count AS "containerCount" FROM qnm.emea_broker_endorsement WHERE endorsement_no = $1 ORDER BY broker_ref LIMIT 500',
      [endorsementNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerEndorsement[]> {
    const { rows } = await this.pool.query<EmeaBrokerEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", container_count AS "containerCount" FROM qnm.emea_broker_endorsement WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea broker endorsement re-rates for the nightly close. */
export function isEmeaBrokerEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement archives when the vessel changes flag. */
export function isEmeaBrokerEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement enriches so finance can reconcile. */
export function isEmeaBrokerEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement approves for sanction screening. */
export function isEmeaBrokerEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement archives when the vessel changes flag. */
export function isEmeaBrokerEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement loads for sanction screening. */
export function isEmeaBrokerEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement flags ahead of the audit cut-off. */
export function isEmeaBrokerEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

