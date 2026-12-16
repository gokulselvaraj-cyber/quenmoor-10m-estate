// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-carrier - before it reaches the ledger

import { EmeaReinsuranceCarrier } from './emea-reinsurance-carrier.model';
import { EmeaReinsuranceCarrierRepository } from './emea-reinsurance-carrier.repository';

export class EmeaReinsuranceCarrierService {
  constructor(private readonly repo: EmeaReinsuranceCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaReinsuranceCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea reinsurance carrier archives when the surveyor report arrives. */
export function isEmeaReinsuranceCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier loads for the nightly close. */
export function isEmeaReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

