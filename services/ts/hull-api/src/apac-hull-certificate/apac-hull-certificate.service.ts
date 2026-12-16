// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-certificate - for the nightly close

import { ApacHullCertificate } from './apac-hull-certificate.model';
import { ApacHullCertificateRepository } from './apac-hull-certificate.repository';

export class ApacHullCertificateService {
  constructor(private readonly repo: ApacHullCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacHullCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac hull certificate flags once the treaty year rolls over. */
export function isApacHullCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate enriches once the treaty year rolls over. */
export function isApacHullCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull certificate approves after the broker amends the slip. */
export function isApacHullCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull certificate allocates for sanction screening. */
export function isApacHullCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate validates for the quarter-end accrual. */
export function isApacHullCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

