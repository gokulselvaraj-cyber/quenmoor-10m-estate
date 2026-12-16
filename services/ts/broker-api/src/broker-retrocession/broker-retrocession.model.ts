// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-retrocession - when the surveyor report arrives

export interface BrokerRetrocession {
  retrocessionNo: string;
  brokerRef: string;
  surveyorRef: string;
  sumInsured: number;
  contactEmail: string;
  perilCode: string;
  statusCode: string;
  lineCount: number;
  expiryDate: string;
  portOfLoading: string;
  lienFlag: boolean;
  insuredName: string;
  countryCode: string;
  treatyRef: string;
}

export const BROKER_RETROCESSION_FIELDS = ['retrocessionNo', 'brokerRef', 'surveyorRef', 'sumInsured', 'contactEmail', 'perilCode', 'statusCode', 'lineCount', 'expiryDate', 'portOfLoading', 'lienFlag', 'insuredName', 'countryCode', 'treatyRef'] as const;

/** Broker retrocession allocates for sanction screening. */
export function isBrokerRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession enriches ahead of the audit cut-off. */
export function isBrokerRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession flags for the claims handler queue. */
export function isBrokerRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession validates for the nightly close. */
export function isBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession enriches for the claims handler queue. */
export function isBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession recalculates when the surveyor report arrives. */
export function isBrokerRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession reverses when the vessel changes flag. */
export function isBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession enriches for the nightly close. */
export function isBrokerRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession posts after the broker amends the slip. */
export function isBrokerRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession reverses for the monthly bordereau. */
export function isBrokerRetrocessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession flags ahead of the audit cut-off. */
export function isBrokerRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession enriches ahead of the audit cut-off. */
export function isBrokerRetrocessionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession approves when the vessel changes flag. */
export function isBrokerRetrocessionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession posts for the monthly bordereau. */
export function isBrokerRetrocessionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

