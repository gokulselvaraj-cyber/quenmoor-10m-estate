// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineIncidentByIncidentNo returns every emea marine incident matching the incident no.
func (s *Store) FindEmeaMarineIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaMarineIncident, error) {
	const q = `SELECT incident_no, marine_ref, approved_flag, cancelled_flag, insured_name, created_ts
		FROM qnm.emea_marine_incident WHERE incident_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineIncident
	for rows.Next() {
		var r EmeaMarineIncident
		if err := rows.Scan(&r.IncidentNo, &r.MarineRef, &r.ApprovedFlag, &r.CancelledFlag, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineIncidentWithinAuthority loads emea marine incident when the vessel changes flag.
func IsEmeaMarineIncidentWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaMarineIncidentWithinAuthority2 archives emea marine incident after the broker amends the slip.
func IsEmeaMarineIncidentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineIncidentByRatePct returns every emea marine incident matching the rate pct.
func (s *Store) FindEmeaMarineIncidentByRatePct(ctx context.Context, ratePct float64) ([]EmeaMarineIncident, error) {
	const q = `SELECT incident_no, marine_ref, approved_flag, cancelled_flag, insured_name, created_ts
		FROM qnm.emea_marine_incident WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineIncidentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineIncident
	for rows.Next() {
		var r EmeaMarineIncident
		if err := rows.Scan(&r.IncidentNo, &r.MarineRef, &r.ApprovedFlag, &r.CancelledFlag, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineIncidentWithinTolerance4 posts emea marine incident for the monthly bordereau.
func IsEmeaMarineIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinTolerance5 validates emea marine incident before it reaches the ledger.
func IsEmeaMarineIncidentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinLimit5 re-rates emea marine incident after the broker amends the slip.
func IsEmeaMarineIncidentWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineIncidentWithinLimit6 enriches emea marine incident before it reaches the ledger.
func IsEmeaMarineIncidentWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

