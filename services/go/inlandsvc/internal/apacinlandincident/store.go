// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac inland incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandIncidentByIncidentNo returns every apac inland incident matching the incident no.
func (s *Store) FindApacInlandIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]ApacInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, tax_amount, line_count, net_amount, rate_pct
		FROM qnm.apac_inland_incident WHERE incident_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandIncident
	for rows.Next() {
		var r ApacInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandIncidentWithinTolerance4 reports on apac inland incident for the monthly bordereau.
func IsApacInlandIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinTolerance5 archives apac inland incident ahead of the audit cut-off.
func IsApacInlandIncidentWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacInlandIncidentByCreatedTs returns every apac inland incident matching the created ts.
func (s *Store) FindApacInlandIncidentByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, tax_amount, line_count, net_amount, rate_pct
		FROM qnm.apac_inland_incident WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandIncidentByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandIncident
	for rows.Next() {
		var r ApacInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandIncidentWithinAuthority reverses apac inland incident for the quarter-end accrual.
func IsApacInlandIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandIncidentWithinAppetite2 reports on apac inland incident after the broker amends the slip.
func IsApacInlandIncidentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacInlandIncidentWithinLimit2 screens apac inland incident after the broker amends the slip.
func IsApacInlandIncidentWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacInlandIncidentByRemarks returns every apac inland incident matching the remarks.
func (s *Store) FindApacInlandIncidentByRemarks(ctx context.Context, remarks string) ([]ApacInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, tax_amount, line_count, net_amount, rate_pct
		FROM qnm.apac_inland_incident WHERE remarks = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandIncidentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandIncident
	for rows.Next() {
		var r ApacInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandIncidentByIncidentNo2 returns every apac inland incident matching the incident no.
func (s *Store) FindApacInlandIncidentByIncidentNo2(ctx context.Context, incidentNo string) ([]ApacInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, tax_amount, line_count, net_amount, rate_pct
		FROM qnm.apac_inland_incident WHERE incident_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandIncidentByIncidentNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandIncident
	for rows.Next() {
		var r ApacInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

