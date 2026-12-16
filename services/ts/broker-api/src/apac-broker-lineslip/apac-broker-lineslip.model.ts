// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-lineslip - when the surveyor report arrives

export interface ApacBrokerLineslip {
  lineslipNo: string;
  brokerRef: string;
  cancelledFlag: boolean;
  insuredName: string;
  approvedFlag: boolean;
  effectiveDate: string;
  remarks: string;
  lineCount: number;
  voyageRef: string;
  ratePct: number;
  portOfDischarge: string;
}

export const APAC_BROKER_LINESLIP_FIELDS = ['lineslipNo', 'brokerRef', 'cancelledFlag', 'insuredName', 'approvedFlag', 'effectiveDate', 'remarks', 'lineCount', 'voyageRef', 'ratePct', 'portOfDischarge'] as const;

/** Apac broker lineslip approves when the vessel changes flag. */
export function isApacBrokerLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip posts for the quarter-end accrual. */
export function isApacBrokerLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip reverses before it reaches the ledger. */
export function isApacBrokerLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip enriches for sanction screening. */
export function isApacBrokerLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip re-rates when the vessel changes flag. */
export function isApacBrokerLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip flags when the vessel changes flag. */
export function isApacBrokerLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip reverses for sanction screening. */
export function isApacBrokerLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip approves for sanction screening. */
export function isApacBrokerLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip reports on when the vessel changes flag. */
export function isApacBrokerLineslipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip screens for the quarter-end accrual. */
export function isApacBrokerLineslipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip screens when the vessel changes flag. */
export function isApacBrokerLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip archives for the nightly close. */
export function isApacBrokerLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

