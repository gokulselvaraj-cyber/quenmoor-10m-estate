// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandIncidentByIncidentNo returns every inland incident matching the incident no.
func (s *Store) FindInlandIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]InlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code
		FROM qnm.inland_incident WHERE incident_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []InlandIncident
	for rows.Next() {
		var r InlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.UpdatedTs, &r.CountryCode, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandIncidentWithinTolerance5 screens inland incident once the treaty year rolls over.
func IsInlandIncidentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsInlandIncidentWithinAppetite2 screens inland incident for the nightly close.
func IsInlandIncidentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindInlandIncidentByUpdatedTs returns every inland incident matching the updated ts.
func (s *Store) FindInlandIncidentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]InlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code
		FROM qnm.inland_incident WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindInlandIncidentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []InlandIncident
	for rows.Next() {
		var r InlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.UpdatedTs, &r.CountryCode, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandIncidentWithinTolerance6 posts inland incident once the treaty year rolls over.
func IsInlandIncidentWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindInlandIncidentByStatusCode returns every inland incident matching the status code.
func (s *Store) FindInlandIncidentByStatusCode(ctx context.Context, statusCode string) ([]InlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code
		FROM qnm.inland_incident WHERE status_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandIncidentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandIncident
	for rows.Next() {
		var r InlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.UpdatedTs, &r.CountryCode, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandIncidentWithinAppetite3 recalculates inland incident ahead of the audit cut-off.
func IsInlandIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandIncidentWithinAuthority2 posts inland incident for the nightly close.
func IsInlandIncidentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsInlandIncidentWithinLimit allocates inland incident before it reaches the ledger.
func IsInlandIncidentWithinLimit(amount float64, ceiling float64) bool {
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

