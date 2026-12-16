// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacBrokerIncident(rec) {
  const errors = [];
  if (!rec.incidentNo || String(rec.incidentNo).trim() === '') errors.push('incident no is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.portOfDischarge || String(rec.portOfDischarge).trim() === '') errors.push('port of discharge is required');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  return errors;
}

export function isApacBrokerIncidentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerIncidentWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerIncidentWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinLimit4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinLimit5(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerIncidentWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerIncidentWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerIncidentWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerIncidentWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinAppetite4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinLimit6(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerIncidentWithinLimit7(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

