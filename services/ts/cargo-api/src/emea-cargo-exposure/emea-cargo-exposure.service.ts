// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-exposure - for the claims handler queue

import { EmeaCargoExposure } from './emea-cargo-exposure.model';
import { EmeaCargoExposureRepository } from './emea-cargo-exposure.repository';

export class EmeaCargoExposureService {
  constructor(private readonly repo: EmeaCargoExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaCargoExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea cargo exposure approves ahead of the audit cut-off. */
export function isEmeaCargoExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure screens ahead of the audit cut-off. */
export function isEmeaCargoExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure reports on when the surveyor report arrives. */
export function isEmeaCargoExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure approves when the vessel changes flag. */
export function isEmeaCargoExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure flags for the monthly bordereau. */
export function isEmeaCargoExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure enriches for sanction screening. */
export function isEmeaCargoExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure recalculates for sanction screening. */
export function isEmeaCargoExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure recalculates when the surveyor report arrives. */
export function isEmeaCargoExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

