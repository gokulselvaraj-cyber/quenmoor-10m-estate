// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-treaty - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineTreaty } from './emea-marine-treaty.model';

export class EmeaMarineTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaMarineTreaty[]> {
    const { rows } = await this.pool.query<EmeaMarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", created_ts AS "createdTs" FROM qnm.emea_marine_treaty WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaMarineTreaty[]> {
    const { rows } = await this.pool.query<EmeaMarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", created_ts AS "createdTs" FROM qnm.emea_marine_treaty WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaMarineTreaty[]> {
    const { rows } = await this.pool.query<EmeaMarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", created_ts AS "createdTs" FROM qnm.emea_marine_treaty WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea marine treaty archives when the surveyor report arrives. */
export function isEmeaMarineTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty reverses after the broker amends the slip. */
export function isEmeaMarineTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty validates for the monthly bordereau. */
export function isEmeaMarineTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty reports on for the monthly bordereau. */
export function isEmeaMarineTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty approves for the nightly close. */
export function isEmeaMarineTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty screens after the broker amends the slip. */
export function isEmeaMarineTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty archives ahead of the audit cut-off. */
export function isEmeaMarineTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty archives after the broker amends the slip. */
export function isEmeaMarineTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty posts for the claims handler queue. */
export function isEmeaMarineTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty posts for the nightly close. */
export function isEmeaMarineTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty reconciles so finance can reconcile. */
export function isEmeaMarineTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty extracts for sanction screening. */
export function isEmeaMarineTreatyWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty reports on when the vessel changes flag. */
export function isEmeaMarineTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

