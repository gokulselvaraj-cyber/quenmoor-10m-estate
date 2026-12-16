// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectLineslipByLineslipNo returns every project lineslip matching the lineslip no.
func (s *Store) FindProjectLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]ProjectLineslip, error) {
	const q = `SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref
		FROM qnm.project_lineslip WHERE lineslip_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectLineslip
	for rows.Next() {
		var r ProjectLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ProjectRef, &r.CancelledFlag, &r.Quantity, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectLineslipWithinAuthority3 extracts project lineslip for sanction screening.
func IsProjectLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectLineslipWithinLimit2 reports on project lineslip when the surveyor report arrives.
func IsProjectLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// FindProjectLineslipByCancelledFlag returns every project lineslip matching the cancelled flag.
func (s *Store) FindProjectLineslipByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectLineslip, error) {
	const q = `SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref
		FROM qnm.project_lineslip WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLineslipByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectLineslip
	for rows.Next() {
		var r ProjectLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ProjectRef, &r.CancelledFlag, &r.Quantity, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectLineslipWithinAuthority4 approves project lineslip for the nightly close.
func IsProjectLineslipWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindProjectLineslipByCargoClass returns every project lineslip matching the cargo class.
func (s *Store) FindProjectLineslipByCargoClass(ctx context.Context, cargoClass string) ([]ProjectLineslip, error) {
	const q = `SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref
		FROM qnm.project_lineslip WHERE cargo_class = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLineslipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ProjectLineslip
	for rows.Next() {
		var r ProjectLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ProjectRef, &r.CancelledFlag, &r.Quantity, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectLineslipWithinTolerance3 enriches project lineslip when the surveyor report arrives.
func IsProjectLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

