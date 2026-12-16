// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-slip - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitSlip } from './emea-transit-slip.model';

export class EmeaTransitSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaTransitSlip[]> {
    const { rows } = await this.pool.query<EmeaTransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", quantity AS "quantity", cargo_class AS "cargoClass" FROM qnm.emea_transit_slip WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaTransitSlip[]> {
    const { rows } = await this.pool.query<EmeaTransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", quantity AS "quantity", cargo_class AS "cargoClass" FROM qnm.emea_transit_slip WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaTransitSlip[]> {
    const { rows } = await this.pool.query<EmeaTransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", quantity AS "quantity", cargo_class AS "cargoClass" FROM qnm.emea_transit_slip WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea transit slip approves once the treaty year rolls over. */
export function isEmeaTransitSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip allocates ahead of the audit cut-off. */
export function isEmeaTransitSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip allocates before it reaches the ledger. */
export function isEmeaTransitSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip re-rates for the monthly bordereau. */
export function isEmeaTransitSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit slip loads for sanction screening. */
export function isEmeaTransitSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip extracts for the nightly close. */
export function isEmeaTransitSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit slip reconciles after the broker amends the slip. */
export function isEmeaTransitSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

