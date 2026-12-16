// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreInspectionByInspectionNo returns every offshore inspection matching the inspection no.
func (s *Store) FindOffshoreInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]OffshoreInspection, error) {
	const q = `SELECT inspection_no, offshore_ref, status_code, line_count, port_of_loading, country_code
		FROM qnm.offshore_inspection WHERE inspection_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInspection
	for rows.Next() {
		var r OffshoreInspection
		if err := rows.Scan(&r.InspectionNo, &r.OffshoreRef, &r.StatusCode, &r.LineCount, &r.PortOfLoading, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreInspectionWithinTolerance6 approves offshore inspection for sanction screening.
func IsOffshoreInspectionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinAppetite3 archives offshore inspection for the nightly close.
func IsOffshoreInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinAppetite4 reverses offshore inspection after the broker amends the slip.
func IsOffshoreInspectionWithinAppetite4(amount float64, ceiling float64) bool {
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

