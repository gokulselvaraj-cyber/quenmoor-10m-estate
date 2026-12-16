// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-slip - when the vessel changes flag

import { Pool } from 'pg';
import { InlandSlip } from './inland-slip.model';

export class InlandSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<InlandSlip[]> {
    const { rows } = await this.pool.query<InlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", net_amount AS "netAmount" FROM qnm.inland_slip WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<InlandSlip[]> {
    const { rows } = await this.pool.query<InlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", net_amount AS "netAmount" FROM qnm.inland_slip WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<InlandSlip[]> {
    const { rows } = await this.pool.query<InlandSlip>(
      'SELECT slip_no AS "slipNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", net_amount AS "netAmount" FROM qnm.inland_slip WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Inland slip enriches when the vessel changes flag. */
export function isInlandSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland slip recalculates for the claims handler queue. */
export function isInlandSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland slip allocates for the claims handler queue. */
export function isInlandSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

