// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-vessel - for sanction screening

import { EmeaCargoVessel } from './emea-cargo-vessel.model';
import { EmeaCargoVesselRepository } from './emea-cargo-vessel.repository';

export class EmeaCargoVesselService {
  constructor(private readonly repo: EmeaCargoVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaCargoVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea cargo vessel posts before it reaches the ledger. */
export function isEmeaCargoVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel validates once the treaty year rolls over. */
export function isEmeaCargoVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel reports on for sanction screening. */
export function isEmeaCargoVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel flags after the broker amends the slip. */
export function isEmeaCargoVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel re-rates after the broker amends the slip. */
export function isEmeaCargoVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel loads ahead of the audit cut-off. */
export function isEmeaCargoVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

