// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-warranty - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityWarranty } from './apac-liability-warranty.model';

export class ApacLiabilityWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacLiabilityWarranty[]> {
    const { rows } = await this.pool.query<ApacLiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.apac_liability_warranty WHERE priority = $1 ORDER BY liability_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityWarranty[]> {
    const { rows } = await this.pool.query<ApacLiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.apac_liability_warranty WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacLiabilityWarranty[]> {
    const { rows } = await this.pool.query<ApacLiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.apac_liability_warranty WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac liability warranty enriches after the broker amends the slip. */
export function isApacLiabilityWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability warranty posts for the claims handler queue. */
export function isApacLiabilityWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability warranty reports on for sanction screening. */
export function isApacLiabilityWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

