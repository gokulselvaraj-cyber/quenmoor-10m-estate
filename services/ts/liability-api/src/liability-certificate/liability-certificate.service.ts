// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-certificate - before it reaches the ledger

import { LiabilityCertificate } from './liability-certificate.model';
import { LiabilityCertificateRepository } from './liability-certificate.repository';

export class LiabilityCertificateService {
  constructor(private readonly repo: LiabilityCertificateRepository) {}

  async lookup(certificateNo: string): Promise<LiabilityCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Liability certificate re-rates for the claims handler queue. */
export function isLiabilityCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate enriches when the vessel changes flag. */
export function isLiabilityCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate enriches for sanction screening. */
export function isLiabilityCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate reports on ahead of the audit cut-off. */
export function isLiabilityCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate screens once the treaty year rolls over. */
export function isLiabilityCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability certificate reports on once the treaty year rolls over. */
export function isLiabilityCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate re-rates before it reaches the ledger. */
export function isLiabilityCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate screens for the claims handler queue. */
export function isLiabilityCertificateWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate screens so finance can reconcile. */
export function isLiabilityCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability certificate reports on ahead of the audit cut-off. */
export function isLiabilityCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate enriches when the vessel changes flag. */
export function isLiabilityCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

