// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-carrier - before it reaches the ledger

import { Pool } from 'pg';
import { CargoCarrier } from './cargo-carrier.model';

export class CargoCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCarrierNo(carrierNo: string): Promise<CargoCarrier[]> {
    const { rows } = await this.pool.query<CargoCarrier>(
      'SELECT carrier_no AS "carrierNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", deductible_amount AS "deductibleAmount" FROM qnm.cargo_carrier WHERE carrier_no = $1 ORDER BY cargo_ref LIMIT 500',
      [carrierNo],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoCarrier[]> {
    const { rows } = await this.pool.query<CargoCarrier>(
      'SELECT carrier_no AS "carrierNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", deductible_amount AS "deductibleAmount" FROM qnm.cargo_carrier WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<CargoCarrier[]> {
    const { rows } = await this.pool.query<CargoCarrier>(
      'SELECT carrier_no AS "carrierNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", deductible_amount AS "deductibleAmount" FROM qnm.cargo_carrier WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Cargo carrier loads when the vessel changes flag. */
export function isCargoCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo carrier reports on when the vessel changes flag. */
export function isCargoCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

