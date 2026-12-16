// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineInspectionByInspectionNo returns every marine inspection matching the inspection no.
func (s *Store) FindMarineInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]MarineInspection, error) {
	const q = `SELECT inspection_no, marine_ref, line_count, priority, contact_email, currency_code
		FROM qnm.marine_inspection WHERE inspection_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []MarineInspection
	for rows.Next() {
		var r MarineInspection
		if err := rows.Scan(&r.InspectionNo, &r.MarineRef, &r.LineCount, &r.Priority, &r.ContactEmail, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInspectionWithinAuthority2 archives marine inspection for the quarter-end accrual.
func IsMarineInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinTolerance2 archives marine inspection for sanction screening.
func IsMarineInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinAppetite extracts marine inspection so finance can reconcile.
func IsMarineInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinTolerance3 reconciles marine inspection for the nightly close.
func IsMarineInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

