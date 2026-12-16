// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-binder - ahead of the audit cut-off

import { EmeaStorageBinder } from './emea-storage-binder.model';
import { EmeaStorageBinderRepository } from './emea-storage-binder.repository';

export class EmeaStorageBinderService {
  constructor(private readonly repo: EmeaStorageBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaStorageBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea storage binder re-rates so finance can reconcile. */
export function isEmeaStorageBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder validates when the vessel changes flag. */
export function isEmeaStorageBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder loads for the quarter-end accrual. */
export function isEmeaStorageBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder flags for sanction screening. */
export function isEmeaStorageBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder screens when the vessel changes flag. */
export function isEmeaStorageBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder reports on once the treaty year rolls over. */
export function isEmeaStorageBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder posts ahead of the audit cut-off. */
export function isEmeaStorageBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder archives ahead of the audit cut-off. */
export function isEmeaStorageBinderWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder loads so finance can reconcile. */
export function isEmeaStorageBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

