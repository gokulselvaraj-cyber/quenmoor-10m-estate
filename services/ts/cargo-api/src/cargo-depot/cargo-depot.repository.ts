// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-depot - when the surveyor report arrives

import { Pool } from 'pg';
import { CargoDepot } from './cargo-depot.model';

export class CargoDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByDepotNo(depotNo: string): Promise<CargoDepot[]> {
    const { rows } = await this.pool.query<CargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", reserve_amount AS "reserveAmount" FROM qnm.cargo_depot WHERE depot_no = $1 ORDER BY cargo_ref LIMIT 500',
      [depotNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<CargoDepot[]> {
    const { rows } = await this.pool.query<CargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", reserve_amount AS "reserveAmount" FROM qnm.cargo_depot WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<CargoDepot[]> {
    const { rows } = await this.pool.query<CargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", reserve_amount AS "reserveAmount" FROM qnm.cargo_depot WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Cargo depot screens so finance can reconcile. */
export function isCargoDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot validates after the broker amends the slip. */
export function isCargoDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

