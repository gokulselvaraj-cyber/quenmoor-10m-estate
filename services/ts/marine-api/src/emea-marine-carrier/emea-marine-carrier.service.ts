// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-carrier - once the treaty year rolls over

import { EmeaMarineCarrier } from './emea-marine-carrier.model';
import { EmeaMarineCarrierRepository } from './emea-marine-carrier.repository';

export class EmeaMarineCarrierService {
  constructor(private readonly repo: EmeaMarineCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaMarineCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea marine carrier loads for sanction screening. */
export function isEmeaMarineCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine carrier extracts for sanction screening. */
export function isEmeaMarineCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine carrier reverses for the monthly bordereau. */
export function isEmeaMarineCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier archives for the claims handler queue. */
export function isEmeaMarineCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine carrier extracts for sanction screening. */
export function isEmeaMarineCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine carrier approves when the vessel changes flag. */
export function isEmeaMarineCarrierWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine carrier loads after the broker amends the slip. */
export function isEmeaMarineCarrierWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier enriches after the broker amends the slip. */
export function isEmeaMarineCarrierWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier archives for sanction screening. */
export function isEmeaMarineCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier reverses so finance can reconcile. */
export function isEmeaMarineCarrierWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine carrier reconciles after the broker amends the slip. */
export function isEmeaMarineCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier approves when the surveyor report arrives. */
export function isEmeaMarineCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

