// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reserve - so finance can reconcile

import { EmeaBrokerReserve } from './emea-broker-reserve.model';
import { EmeaBrokerReserveRepository } from './emea-broker-reserve.repository';

export class EmeaBrokerReserveService {
  constructor(private readonly repo: EmeaBrokerReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaBrokerReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea broker reserve validates for the claims handler queue. */
export function isEmeaBrokerReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve enriches before it reaches the ledger. */
export function isEmeaBrokerReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve screens once the treaty year rolls over. */
export function isEmeaBrokerReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve posts for the claims handler queue. */
export function isEmeaBrokerReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve posts ahead of the audit cut-off. */
export function isEmeaBrokerReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reverses ahead of the audit cut-off. */
export function isEmeaBrokerReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve screens for the claims handler queue. */
export function isEmeaBrokerReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve screens once the treaty year rolls over. */
export function isEmeaBrokerReserveWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve archives before it reaches the ledger. */
export function isEmeaBrokerReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reverses so finance can reconcile. */
export function isEmeaBrokerReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reverses before it reaches the ledger. */
export function isEmeaBrokerReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve archives when the vessel changes flag. */
export function isEmeaBrokerReserveWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

