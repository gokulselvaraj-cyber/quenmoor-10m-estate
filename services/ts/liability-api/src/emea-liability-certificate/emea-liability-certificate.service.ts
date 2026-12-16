// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-certificate - after the broker amends the slip

import { EmeaLiabilityCertificate } from './emea-liability-certificate.model';
import { EmeaLiabilityCertificateRepository } from './emea-liability-certificate.repository';

export class EmeaLiabilityCertificateService {
  constructor(private readonly repo: EmeaLiabilityCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaLiabilityCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea liability certificate approves for the claims handler queue. */
export function isEmeaLiabilityCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate validates after the broker amends the slip. */
export function isEmeaLiabilityCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate screens for the claims handler queue. */
export function isEmeaLiabilityCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate allocates for sanction screening. */
export function isEmeaLiabilityCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate screens when the surveyor report arrives. */
export function isEmeaLiabilityCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate archives for sanction screening. */
export function isEmeaLiabilityCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate posts for the monthly bordereau. */
export function isEmeaLiabilityCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate flags for the quarter-end accrual. */
export function isEmeaLiabilityCertificateWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reconciles for the nightly close. */
export function isEmeaLiabilityCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate allocates for the nightly close. */
export function isEmeaLiabilityCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate extracts when the vessel changes flag. */
export function isEmeaLiabilityCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate archives before it reaches the ledger. */
export function isEmeaLiabilityCertificateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reconciles for the nightly close. */
export function isEmeaLiabilityCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate re-rates for sanction screening. */
export function isEmeaLiabilityCertificateWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

