// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-certificate - for the monthly bordereau

export interface ApacReinsuranceCertificate {
  certificateNo: string;
  reinsuranceRef: string;
  sumInsured: number;
  surveyorRef: string;
  contactEmail: string;
  deductibleAmount: number;
  countryCode: string;
  treatyRef: string;
  voyageRef: string;
  cargoClass: string;
  currencyCode: string;
  lienFlag: boolean;
  portOfDischarge: string;
}

export const APAC_REINSURANCE_CERTIFICATE_FIELDS = ['certificateNo', 'reinsuranceRef', 'sumInsured', 'surveyorRef', 'contactEmail', 'deductibleAmount', 'countryCode', 'treatyRef', 'voyageRef', 'cargoClass', 'currencyCode', 'lienFlag', 'portOfDischarge'] as const;

/** Apac reinsurance certificate flags for the nightly close. */
export function isApacReinsuranceCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate approves when the vessel changes flag. */
export function isApacReinsuranceCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reverses so finance can reconcile. */
export function isApacReinsuranceCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reverses before it reaches the ledger. */
export function isApacReinsuranceCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate enriches after the broker amends the slip. */
export function isApacReinsuranceCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate approves when the surveyor report arrives. */
export function isApacReinsuranceCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reverses for the quarter-end accrual. */
export function isApacReinsuranceCertificateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

