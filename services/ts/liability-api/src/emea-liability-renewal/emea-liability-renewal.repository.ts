// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-renewal - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityRenewal } from './emea-liability-renewal.model';

export class EmeaLiabilityRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaLiabilityRenewal[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_liability_renewal WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByPortOfLoading2(portOfLoading: string): Promise<EmeaLiabilityRenewal[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_liability_renewal WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<EmeaLiabilityRenewal[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 500',
      [renewalNo],
    );
    return rows;
  }

}

/** Emea liability renewal validates ahead of the audit cut-off. */
export function isEmeaLiabilityRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal approves when the vessel changes flag. */
export function isEmeaLiabilityRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal flags once the treaty year rolls over. */
export function isEmeaLiabilityRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal approves before it reaches the ledger. */
export function isEmeaLiabilityRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal reports on ahead of the audit cut-off. */
export function isEmeaLiabilityRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal re-rates once the treaty year rolls over. */
export function isEmeaLiabilityRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal reports on for sanction screening. */
export function isEmeaLiabilityRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal approves once the treaty year rolls over. */
export function isEmeaLiabilityRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal reports on before it reaches the ledger. */
export function isEmeaLiabilityRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal reports on for the claims handler queue. */
export function isEmeaLiabilityRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal allocates when the surveyor report arrives. */
export function isEmeaLiabilityRenewalWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

