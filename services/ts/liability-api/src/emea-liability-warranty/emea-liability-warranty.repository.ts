// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-warranty - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityWarranty } from './emea-liability-warranty.model';

export class EmeaLiabilityWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaLiabilityWarranty[]> {
    const { rows } = await this.pool.query<EmeaLiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_liability_warranty WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityWarranty[]> {
    const { rows } = await this.pool.query<EmeaLiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_liability_warranty WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaLiabilityWarranty[]> {
    const { rows } = await this.pool.query<EmeaLiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.emea_liability_warranty WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea liability warranty posts for sanction screening. */
export function isEmeaLiabilityWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability warranty loads for the claims handler queue. */
export function isEmeaLiabilityWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability warranty reconciles before it reaches the ledger. */
export function isEmeaLiabilityWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability warranty flags after the broker amends the slip. */
export function isEmeaLiabilityWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability warranty validates when the surveyor report arrives. */
export function isEmeaLiabilityWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability warranty flags when the surveyor report arrives. */
export function isEmeaLiabilityWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability warranty reconciles for the nightly close. */
export function isEmeaLiabilityWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

