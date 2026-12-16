// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-certificate - for the claims handler queue

import { InlandCertificate } from './inland-certificate.model';
import { InlandCertificateRepository } from './inland-certificate.repository';

export class InlandCertificateService {
  constructor(private readonly repo: InlandCertificateRepository) {}

  async lookup(certificateNo: string): Promise<InlandCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Inland certificate reverses so finance can reconcile. */
export function isInlandCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland certificate posts after the broker amends the slip. */
export function isInlandCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland certificate loads for the monthly bordereau. */
export function isInlandCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland certificate posts when the surveyor report arrives. */
export function isInlandCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate extracts for the claims handler queue. */
export function isInlandCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

