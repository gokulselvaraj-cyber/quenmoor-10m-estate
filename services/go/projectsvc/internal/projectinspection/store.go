// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectInspectionByInspectionNo returns every project inspection matching the inspection no.
func (s *Store) FindProjectInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]ProjectInspection, error) {
	const q = `SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date
		FROM qnm.project_inspection WHERE inspection_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectInspection
	for rows.Next() {
		var r ProjectInspection
		if err := rows.Scan(&r.InspectionNo, &r.ProjectRef, &r.PortOfLoading, &r.StatusCode, &r.CancelledFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectInspectionWithinTolerance3 archives project inspection for the quarter-end accrual.
func IsProjectInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectInspectionWithinAuthority approves project inspection ahead of the audit cut-off.
func IsProjectInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectInspectionWithinAppetite approves project inspection for the nightly close.
func IsProjectInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

