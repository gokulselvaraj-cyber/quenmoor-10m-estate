// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-slip - for the monthly bordereau

import { EmeaStorageSlip } from './emea-storage-slip.model';
import { EmeaStorageSlipRepository } from './emea-storage-slip.repository';

export class EmeaStorageSlipService {
  constructor(private readonly repo: EmeaStorageSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaStorageSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea storage slip enriches for the quarter-end accrual. */
export function isEmeaStorageSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip extracts for sanction screening. */
export function isEmeaStorageSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip allocates before it reaches the ledger. */
export function isEmeaStorageSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip archives for the claims handler queue. */
export function isEmeaStorageSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip approves for the nightly close. */
export function isEmeaStorageSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip approves before it reaches the ledger. */
export function isEmeaStorageSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip archives ahead of the audit cut-off. */
export function isEmeaStorageSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip reverses for the claims handler queue. */
export function isEmeaStorageSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip allocates when the vessel changes flag. */
export function isEmeaStorageSlipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage slip validates so finance can reconcile. */
export function isEmeaStorageSlipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

