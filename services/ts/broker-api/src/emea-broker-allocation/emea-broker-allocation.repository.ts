// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-allocation - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerAllocation } from './emea-broker-allocation.model';

export class EmeaBrokerAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaBrokerAllocation[]> {
    const { rows } = await this.pool.query<EmeaBrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", sum_insured AS "sumInsured" FROM qnm.emea_broker_allocation WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaBrokerAllocation[]> {
    const { rows } = await this.pool.query<EmeaBrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", sum_insured AS "sumInsured" FROM qnm.emea_broker_allocation WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<EmeaBrokerAllocation[]> {
    const { rows } = await this.pool.query<EmeaBrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", sum_insured AS "sumInsured" FROM qnm.emea_broker_allocation WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea broker allocation loads for the nightly close. */
export function isEmeaBrokerAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker allocation recalculates after the broker amends the slip. */
export function isEmeaBrokerAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker allocation approves once the treaty year rolls over. */
export function isEmeaBrokerAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation extracts for the nightly close. */
export function isEmeaBrokerAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation validates for the monthly bordereau. */
export function isEmeaBrokerAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

