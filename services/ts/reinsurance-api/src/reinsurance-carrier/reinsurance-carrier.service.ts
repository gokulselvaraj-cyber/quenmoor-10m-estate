// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-carrier - when the vessel changes flag

import { ReinsuranceCarrier } from './reinsurance-carrier.model';
import { ReinsuranceCarrierRepository } from './reinsurance-carrier.repository';

export class ReinsuranceCarrierService {
  constructor(private readonly repo: ReinsuranceCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ReinsuranceCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Reinsurance carrier allocates for sanction screening. */
export function isReinsuranceCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier screens for the nightly close. */
export function isReinsuranceCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier reports on for the claims handler queue. */
export function isReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier posts so finance can reconcile. */
export function isReinsuranceCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier validates for the nightly close. */
export function isReinsuranceCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier archives for the claims handler queue. */
export function isReinsuranceCarrierWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

