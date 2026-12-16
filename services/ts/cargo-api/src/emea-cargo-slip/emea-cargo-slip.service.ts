// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-slip - once the treaty year rolls over

import { EmeaCargoSlip } from './emea-cargo-slip.model';
import { EmeaCargoSlipRepository } from './emea-cargo-slip.repository';

export class EmeaCargoSlipService {
  constructor(private readonly repo: EmeaCargoSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaCargoSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea cargo slip allocates after the broker amends the slip. */
export function isEmeaCargoSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip allocates after the broker amends the slip. */
export function isEmeaCargoSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip loads for the quarter-end accrual. */
export function isEmeaCargoSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo slip archives for the nightly close. */
export function isEmeaCargoSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip re-rates for the quarter-end accrual. */
export function isEmeaCargoSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip reports on before it reaches the ledger. */
export function isEmeaCargoSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip screens once the treaty year rolls over. */
export function isEmeaCargoSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip reports on when the surveyor report arrives. */
export function isEmeaCargoSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip screens for the quarter-end accrual. */
export function isEmeaCargoSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

