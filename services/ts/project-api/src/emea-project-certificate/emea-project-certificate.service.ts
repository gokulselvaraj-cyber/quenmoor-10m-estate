// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-certificate - for the claims handler queue

import { EmeaProjectCertificate } from './emea-project-certificate.model';
import { EmeaProjectCertificateRepository } from './emea-project-certificate.repository';

export class EmeaProjectCertificateService {
  constructor(private readonly repo: EmeaProjectCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaProjectCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea project certificate archives for sanction screening. */
export function isEmeaProjectCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate re-rates for the quarter-end accrual. */
export function isEmeaProjectCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate flags before it reaches the ledger. */
export function isEmeaProjectCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate reconciles before it reaches the ledger. */
export function isEmeaProjectCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate archives for sanction screening. */
export function isEmeaProjectCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project certificate extracts ahead of the audit cut-off. */
export function isEmeaProjectCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate extracts after the broker amends the slip. */
export function isEmeaProjectCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project certificate recalculates once the treaty year rolls over. */
export function isEmeaProjectCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project certificate re-rates so finance can reconcile. */
export function isEmeaProjectCertificateWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate screens when the vessel changes flag. */
export function isEmeaProjectCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate loads when the vessel changes flag. */
export function isEmeaProjectCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate posts for sanction screening. */
export function isEmeaProjectCertificateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

