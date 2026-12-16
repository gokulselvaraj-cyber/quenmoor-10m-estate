// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-container - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaLiabilityContainer } from './emea-liability-container.model';

export class EmeaLiabilityContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaLiabilityContainer[]> {
    const { rows } = await this.pool.query<EmeaLiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", approved_flag AS "approvedFlag" FROM qnm.emea_liability_container WHERE country_code = $1 ORDER BY liability_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityContainer[]> {
    const { rows } = await this.pool.query<EmeaLiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", approved_flag AS "approvedFlag" FROM qnm.emea_liability_container WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityContainer[]> {
    const { rows } = await this.pool.query<EmeaLiabilityContainer>(
      'SELECT container_no AS "containerNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", approved_flag AS "approvedFlag" FROM qnm.emea_liability_container WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

}

/** Emea liability container posts once the treaty year rolls over. */
export function isEmeaLiabilityContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container validates before it reaches the ledger. */
export function isEmeaLiabilityContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container reports on when the vessel changes flag. */
export function isEmeaLiabilityContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container extracts so finance can reconcile. */
export function isEmeaLiabilityContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container approves when the vessel changes flag. */
export function isEmeaLiabilityContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container approves before it reaches the ledger. */
export function isEmeaLiabilityContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container approves for sanction screening. */
export function isEmeaLiabilityContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container allocates so finance can reconcile. */
export function isEmeaLiabilityContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

