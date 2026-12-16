// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-port - when the vessel changes flag

import { EmeaFleetPort } from './emea-fleet-port.model';
import { EmeaFleetPortRepository } from './emea-fleet-port.repository';

export class EmeaFleetPortService {
  constructor(private readonly repo: EmeaFleetPortRepository) {}

  async lookup(portNo: string): Promise<EmeaFleetPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Emea fleet port flags when the vessel changes flag. */
export function isEmeaFleetPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port flags for sanction screening. */
export function isEmeaFleetPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet port reports on after the broker amends the slip. */
export function isEmeaFleetPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet port loads for sanction screening. */
export function isEmeaFleetPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet port posts for the nightly close. */
export function isEmeaFleetPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

