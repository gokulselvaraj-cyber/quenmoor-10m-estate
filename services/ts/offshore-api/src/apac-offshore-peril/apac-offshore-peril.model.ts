// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-peril - ahead of the audit cut-off

export interface ApacOffshorePeril {
  perilNo: string;
  offshoreRef: string;
  netAmount: number;
  surveyorRef: string;
  ratePct: number;
  portOfLoading: string;
  taxAmount: number;
  insuredName: string;
  brokerRef: string;
  priority: number;
  portOfDischarge: string;
  countryCode: string;
}

export const APAC_OFFSHORE_PERIL_FIELDS = ['perilNo', 'offshoreRef', 'netAmount', 'surveyorRef', 'ratePct', 'portOfLoading', 'taxAmount', 'insuredName', 'brokerRef', 'priority', 'portOfDischarge', 'countryCode'] as const;

/** Apac offshore peril loads for the quarter-end accrual. */
export function isApacOffshorePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril enriches for the monthly bordereau. */
export function isApacOffshorePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore peril approves for the quarter-end accrual. */
export function isApacOffshorePerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril enriches for the nightly close. */
export function isApacOffshorePerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril allocates for sanction screening. */
export function isApacOffshorePerilWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore peril validates once the treaty year rolls over. */
export function isApacOffshorePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

