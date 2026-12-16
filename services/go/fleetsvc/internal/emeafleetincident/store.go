// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetIncidentByIncidentNo returns every emea fleet incident matching the incident no.
func (s *Store) FindEmeaFleetIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, port_of_loading, deductible_amount, quantity, port_of_discharge
		FROM qnm.emea_fleet_incident WHERE incident_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetIncident
	for rows.Next() {
		var r EmeaFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.PortOfLoading, &r.DeductibleAmount, &r.Quantity, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetIncidentByPortOfDischarge returns every emea fleet incident matching the port of discharge.
func (s *Store) FindEmeaFleetIncidentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, port_of_loading, deductible_amount, quantity, port_of_discharge
		FROM qnm.emea_fleet_incident WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetIncidentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetIncident
	for rows.Next() {
		var r EmeaFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.PortOfLoading, &r.DeductibleAmount, &r.Quantity, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetIncidentWithinTolerance5 reports on emea fleet incident ahead of the audit cut-off.
func IsEmeaFleetIncidentWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetIncidentWithinTolerance6 flags emea fleet incident so finance can reconcile.
func IsEmeaFleetIncidentWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetIncidentWithinLimit2 screens emea fleet incident for the quarter-end accrual.
func IsEmeaFleetIncidentWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetIncidentWithinAppetite4 approves emea fleet incident once the treaty year rolls over.
func IsEmeaFleetIncidentWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

