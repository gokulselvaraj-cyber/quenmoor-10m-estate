// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cancellation - when the vessel changes flag

import { EmeaBrokerCancellation } from './emea-broker-cancellation.model';
import { EmeaBrokerCancellationRepository } from './emea-broker-cancellation.repository';

export class EmeaBrokerCancellationService {
  constructor(private readonly repo: EmeaBrokerCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaBrokerCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea broker cancellation re-rates after the broker amends the slip. */
export function isEmeaBrokerCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reverses so finance can reconcile. */
export function isEmeaBrokerCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation flags for sanction screening. */
export function isEmeaBrokerCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation allocates for the monthly bordereau. */
export function isEmeaBrokerCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation recalculates for the nightly close. */
export function isEmeaBrokerCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation validates after the broker amends the slip. */
export function isEmeaBrokerCancellationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation extracts for the quarter-end accrual. */
export function isEmeaBrokerCancellationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation archives for the nightly close. */
export function isEmeaBrokerCancellationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation extracts when the surveyor report arrives. */
export function isEmeaBrokerCancellationWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

