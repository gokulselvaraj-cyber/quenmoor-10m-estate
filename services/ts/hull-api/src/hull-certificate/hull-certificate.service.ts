// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-certificate - after the broker amends the slip

import { HullCertificate } from './hull-certificate.model';
import { HullCertificateRepository } from './hull-certificate.repository';

export class HullCertificateService {
  constructor(private readonly repo: HullCertificateRepository) {}

  async lookup(certificateNo: string): Promise<HullCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Hull certificate re-rates ahead of the audit cut-off. */
export function isHullCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate loads so finance can reconcile. */
export function isHullCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull certificate recalculates when the vessel changes flag. */
export function isHullCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull certificate validates when the surveyor report arrives. */
export function isHullCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate re-rates for the nightly close. */
export function isHullCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate extracts once the treaty year rolls over. */
export function isHullCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull certificate recalculates for sanction screening. */
export function isHullCertificateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate loads before it reaches the ledger. */
export function isHullCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull certificate extracts when the vessel changes flag. */
export function isHullCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

