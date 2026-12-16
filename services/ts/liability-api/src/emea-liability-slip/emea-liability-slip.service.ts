// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-slip - before it reaches the ledger

import { EmeaLiabilitySlip } from './emea-liability-slip.model';
import { EmeaLiabilitySlipRepository } from './emea-liability-slip.repository';

export class EmeaLiabilitySlipService {
  constructor(private readonly repo: EmeaLiabilitySlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaLiabilitySlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea liability slip allocates so finance can reconcile. */
export function isEmeaLiabilitySlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability slip extracts for the nightly close. */
export function isEmeaLiabilitySlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip recalculates for sanction screening. */
export function isEmeaLiabilitySlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip allocates for the nightly close. */
export function isEmeaLiabilitySlipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip reconciles when the surveyor report arrives. */
export function isEmeaLiabilitySlipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip enriches for the monthly bordereau. */
export function isEmeaLiabilitySlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability slip recalculates so finance can reconcile. */
export function isEmeaLiabilitySlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip reports on when the vessel changes flag. */
export function isEmeaLiabilitySlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip recalculates ahead of the audit cut-off. */
export function isEmeaLiabilitySlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability slip recalculates for the monthly bordereau. */
export function isEmeaLiabilitySlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip approves after the broker amends the slip. */
export function isEmeaLiabilitySlipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability slip recalculates once the treaty year rolls over. */
export function isEmeaLiabilitySlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

