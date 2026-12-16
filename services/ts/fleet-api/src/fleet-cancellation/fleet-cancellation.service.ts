// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-cancellation - for sanction screening

import { FleetCancellation } from './fleet-cancellation.model';
import { FleetCancellationRepository } from './fleet-cancellation.repository';

export class FleetCancellationService {
  constructor(private readonly repo: FleetCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<FleetCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Fleet cancellation re-rates ahead of the audit cut-off. */
export function isFleetCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation reports on for sanction screening. */
export function isFleetCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation flags before it reaches the ledger. */
export function isFleetCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation loads when the surveyor report arrives. */
export function isFleetCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

