// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectRenewalByRenewalNo returns every project renewal matching the renewal no.
func (s *Store) FindProjectRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]ProjectRenewal, error) {
	const q = `SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code
		FROM qnm.project_renewal WHERE renewal_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectRenewal
	for rows.Next() {
		var r ProjectRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ProjectRef, &r.ApprovedFlag, &r.GrossWeightKg, &r.ContainerCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectRenewalWithinAuthority3 allocates project renewal before it reaches the ledger.
func IsProjectRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectRenewalWithinTolerance reconciles project renewal for the nightly close.
func IsProjectRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

