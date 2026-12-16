// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-certificate - when the surveyor report arrives

import { ApacLiabilityCertificate } from './apac-liability-certificate.model';
import { ApacLiabilityCertificateRepository } from './apac-liability-certificate.repository';

export class ApacLiabilityCertificateService {
  constructor(private readonly repo: ApacLiabilityCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacLiabilityCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac liability certificate validates once the treaty year rolls over. */
export function isApacLiabilityCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate reverses so finance can reconcile. */
export function isApacLiabilityCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate extracts before it reaches the ledger. */
export function isApacLiabilityCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate screens for sanction screening. */
export function isApacLiabilityCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate enriches for the claims handler queue. */
export function isApacLiabilityCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate posts for the monthly bordereau. */
export function isApacLiabilityCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

