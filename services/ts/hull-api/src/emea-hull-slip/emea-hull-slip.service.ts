// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-slip - when the vessel changes flag

import { EmeaHullSlip } from './emea-hull-slip.model';
import { EmeaHullSlipRepository } from './emea-hull-slip.repository';

export class EmeaHullSlipService {
  constructor(private readonly repo: EmeaHullSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaHullSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea hull slip reverses for sanction screening. */
export function isEmeaHullSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip screens when the vessel changes flag. */
export function isEmeaHullSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip reports on for the claims handler queue. */
export function isEmeaHullSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip approves when the vessel changes flag. */
export function isEmeaHullSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip enriches once the treaty year rolls over. */
export function isEmeaHullSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip approves for the nightly close. */
export function isEmeaHullSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull slip extracts for the claims handler queue. */
export function isEmeaHullSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull slip extracts when the surveyor report arrives. */
export function isEmeaHullSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

