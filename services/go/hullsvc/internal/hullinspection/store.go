// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullInspectionByInspectionNo returns every hull inspection matching the inspection no.
func (s *Store) FindHullInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]HullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount
		FROM qnm.hull_inspection WHERE inspection_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []HullInspection
	for rows.Next() {
		var r HullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.Priority, &r.CreatedTs, &r.ApprovedFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInspectionWithinAuthority4 flags hull inspection for the monthly bordereau.
func IsHullInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindHullInspectionByApprovedFlag returns every hull inspection matching the approved flag.
func (s *Store) FindHullInspectionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount
		FROM qnm.hull_inspection WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullInspectionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullInspection
	for rows.Next() {
		var r HullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.Priority, &r.CreatedTs, &r.ApprovedFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullInspectionByTaxAmount returns every hull inspection matching the tax amount.
func (s *Store) FindHullInspectionByTaxAmount(ctx context.Context, taxAmount float64) ([]HullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount
		FROM qnm.hull_inspection WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullInspectionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []HullInspection
	for rows.Next() {
		var r HullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.Priority, &r.CreatedTs, &r.ApprovedFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullInspectionByDeductibleAmount returns every hull inspection matching the deductible amount.
func (s *Store) FindHullInspectionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]HullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount
		FROM qnm.hull_inspection WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullInspectionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []HullInspection
	for rows.Next() {
		var r HullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.Priority, &r.CreatedTs, &r.ApprovedFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullInspectionByStatusCode returns every hull inspection matching the status code.
func (s *Store) FindHullInspectionByStatusCode(ctx context.Context, statusCode string) ([]HullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount
		FROM qnm.hull_inspection WHERE status_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullInspectionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []HullInspection
	for rows.Next() {
		var r HullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.Priority, &r.CreatedTs, &r.ApprovedFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInspectionWithinTolerance5 recalculates hull inspection for the quarter-end accrual.
func IsHullInspectionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsHullInspectionWithinTolerance6 allocates hull inspection so finance can reconcile.
func IsHullInspectionWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsHullInspectionWithinAppetite enriches hull inspection for the monthly bordereau.
func IsHullInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

