// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-bordereau - for the monthly bordereau

export interface EmeaBrokerBordereau {
  bordereauNo: string;
  brokerRef: string;
  perilCode: string;
  surveyorRef: string;
  sumInsured: number;
  lineCount: number;
  voyageRef: string;
  approvedFlag: boolean;
  portOfLoading: string;
  expiryDate: string;
  settlementDate: string;
  updatedTs?: string;
}

export const EMEA_BROKER_BORDEREAU_FIELDS = ['bordereauNo', 'brokerRef', 'perilCode', 'surveyorRef', 'sumInsured', 'lineCount', 'voyageRef', 'approvedFlag', 'portOfLoading', 'expiryDate', 'settlementDate', 'updatedTs'] as const;

/** Emea broker bordereau reverses when the vessel changes flag. */
export function isEmeaBrokerBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reconciles for the monthly bordereau. */
export function isEmeaBrokerBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau approves ahead of the audit cut-off. */
export function isEmeaBrokerBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau validates for the monthly bordereau. */
export function isEmeaBrokerBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau extracts for sanction screening. */
export function isEmeaBrokerBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau validates for the nightly close. */
export function isEmeaBrokerBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau loads so finance can reconcile. */
export function isEmeaBrokerBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau enriches once the treaty year rolls over. */
export function isEmeaBrokerBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau flags for the claims handler queue. */
export function isEmeaBrokerBordereauWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau extracts for the quarter-end accrual. */
export function isEmeaBrokerBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses for the claims handler queue. */
export function isEmeaBrokerBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses so finance can reconcile. */
export function isEmeaBrokerBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

