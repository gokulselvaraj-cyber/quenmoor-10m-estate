// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectIncidentByIncidentNo returns every project incident matching the incident no.
func (s *Store) FindProjectIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]ProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag
		FROM qnm.project_incident WHERE incident_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectIncident
	for rows.Next() {
		var r ProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.RatePct, &r.BrokerRef, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectIncidentWithinAuthority3 re-rates project incident ahead of the audit cut-off.
func IsProjectIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinAppetite reconciles project incident for the quarter-end accrual.
func IsProjectIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinAuthority4 extracts project incident so finance can reconcile.
func IsProjectIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinTolerance2 archives project incident before it reaches the ledger.
func IsProjectIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindProjectIncidentByPriority returns every project incident matching the priority.
func (s *Store) FindProjectIncidentByPriority(ctx context.Context, priority int) ([]ProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag
		FROM qnm.project_incident WHERE priority = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindProjectIncidentByPriority: %w", err)
	}
	defer rows.Close()
	var out []ProjectIncident
	for rows.Next() {
		var r ProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.RatePct, &r.BrokerRef, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

