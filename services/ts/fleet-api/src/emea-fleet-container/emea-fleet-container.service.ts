// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-container - ahead of the audit cut-off

import { EmeaFleetContainer } from './emea-fleet-container.model';
import { EmeaFleetContainerRepository } from './emea-fleet-container.repository';

export class EmeaFleetContainerService {
  constructor(private readonly repo: EmeaFleetContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaFleetContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea fleet container loads after the broker amends the slip. */
export function isEmeaFleetContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet container validates when the surveyor report arrives. */
export function isEmeaFleetContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet container reports on so finance can reconcile. */
export function isEmeaFleetContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet container validates for the quarter-end accrual. */
export function isEmeaFleetContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet container screens for the quarter-end accrual. */
export function isEmeaFleetContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet container validates when the vessel changes flag. */
export function isEmeaFleetContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

