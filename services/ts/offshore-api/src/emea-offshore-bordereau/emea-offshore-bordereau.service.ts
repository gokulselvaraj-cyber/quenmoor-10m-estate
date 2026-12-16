// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-bordereau - for the nightly close

import { EmeaOffshoreBordereau } from './emea-offshore-bordereau.model';
import { EmeaOffshoreBordereauRepository } from './emea-offshore-bordereau.repository';

export class EmeaOffshoreBordereauService {
  constructor(private readonly repo: EmeaOffshoreBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaOffshoreBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea offshore bordereau extracts once the treaty year rolls over. */
export function isEmeaOffshoreBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau reverses for sanction screening. */
export function isEmeaOffshoreBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau flags after the broker amends the slip. */
export function isEmeaOffshoreBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau re-rates when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau approves for the nightly close. */
export function isEmeaOffshoreBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

