// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-certificate - after the broker amends the slip

import { ApacProjectCertificate } from './apac-project-certificate.model';
import { ApacProjectCertificateRepository } from './apac-project-certificate.repository';

export class ApacProjectCertificateService {
  constructor(private readonly repo: ApacProjectCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacProjectCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac project certificate screens once the treaty year rolls over. */
export function isApacProjectCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project certificate reconciles for sanction screening. */
export function isApacProjectCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project certificate validates for sanction screening. */
export function isApacProjectCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate enriches for the claims handler queue. */
export function isApacProjectCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project certificate recalculates after the broker amends the slip. */
export function isApacProjectCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate reverses ahead of the audit cut-off. */
export function isApacProjectCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project certificate loads for the monthly bordereau. */
export function isApacProjectCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate validates for the monthly bordereau. */
export function isApacProjectCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate screens ahead of the audit cut-off. */
export function isApacProjectCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

