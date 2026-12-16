// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-certificate - for the nightly close

export interface EmeaBrokerCertificate {
  certificateNo: string;
  brokerRef: string;
  surveyorRef: string;
  ratePct: number;
  insuredName: string;
  perilCode: string;
  treatyRef: string;
  reserveAmount: number;
  createdBy: string;
  sumInsured: number;
  countryCode: string;
}

export const EMEA_BROKER_CERTIFICATE_FIELDS = ['certificateNo', 'brokerRef', 'surveyorRef', 'ratePct', 'insuredName', 'perilCode', 'treatyRef', 'reserveAmount', 'createdBy', 'sumInsured', 'countryCode'] as const;

/** Emea broker certificate allocates once the treaty year rolls over. */
export function isEmeaBrokerCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate enriches when the surveyor report arrives. */
export function isEmeaBrokerCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate reports on for the monthly bordereau. */
export function isEmeaBrokerCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate posts once the treaty year rolls over. */
export function isEmeaBrokerCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate enriches for the nightly close. */
export function isEmeaBrokerCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate approves once the treaty year rolls over. */
export function isEmeaBrokerCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate approves for the nightly close. */
export function isEmeaBrokerCertificateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate recalculates so finance can reconcile. */
export function isEmeaBrokerCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate posts for the nightly close. */
export function isEmeaBrokerCertificateWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate reverses for the quarter-end accrual. */
export function isEmeaBrokerCertificateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

