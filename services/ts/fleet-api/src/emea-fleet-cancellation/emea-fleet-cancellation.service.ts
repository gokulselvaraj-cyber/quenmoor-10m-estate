// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cancellation - before it reaches the ledger

import { EmeaFleetCancellation } from './emea-fleet-cancellation.model';
import { EmeaFleetCancellationRepository } from './emea-fleet-cancellation.repository';

export class EmeaFleetCancellationService {
  constructor(private readonly repo: EmeaFleetCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaFleetCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea fleet cancellation approves for the quarter-end accrual. */
export function isEmeaFleetCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation allocates when the surveyor report arrives. */
export function isEmeaFleetCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation validates ahead of the audit cut-off. */
export function isEmeaFleetCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reports on after the broker amends the slip. */
export function isEmeaFleetCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation loads when the vessel changes flag. */
export function isEmeaFleetCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

