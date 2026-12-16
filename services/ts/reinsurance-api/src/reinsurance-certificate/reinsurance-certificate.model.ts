// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-certificate - before it reaches the ledger

export interface ReinsuranceCertificate {
  certificateNo: string;
  reinsuranceRef: string;
  lineCount: number;
  updatedTs?: string;
  sumInsured: number;
  createdTs?: string;
  ratePct: number;
  priority: number;
  voyageRef: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
}

export const REINSURANCE_CERTIFICATE_FIELDS = ['certificateNo', 'reinsuranceRef', 'lineCount', 'updatedTs', 'sumInsured', 'createdTs', 'ratePct', 'priority', 'voyageRef', 'cancelledFlag', 'portOfDischarge'] as const;

/** Reinsurance certificate re-rates when the vessel changes flag. */
export function isReinsuranceCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate re-rates for the monthly bordereau. */
export function isReinsuranceCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate allocates after the broker amends the slip. */
export function isReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate re-rates once the treaty year rolls over. */
export function isReinsuranceCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate enriches ahead of the audit cut-off. */
export function isReinsuranceCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

