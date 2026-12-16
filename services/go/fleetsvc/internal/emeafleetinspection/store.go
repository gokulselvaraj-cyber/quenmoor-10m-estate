// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetInspectionByInspectionNo returns every emea fleet inspection matching the inspection no.
func (s *Store) FindEmeaFleetInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaFleetInspection, error) {
	const q = `SELECT inspection_no, fleet_ref, peril_code, priority, tax_amount, approved_flag
		FROM qnm.emea_fleet_inspection WHERE inspection_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInspection
	for rows.Next() {
		var r EmeaFleetInspection
		if err := rows.Scan(&r.InspectionNo, &r.FleetRef, &r.PerilCode, &r.Priority, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInspectionWithinTolerance4 posts emea fleet inspection when the surveyor report arrives.
func IsEmeaFleetInspectionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinTolerance5 loads emea fleet inspection before it reaches the ledger.
func IsEmeaFleetInspectionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinTolerance6 extracts emea fleet inspection after the broker amends the slip.
func IsEmeaFleetInspectionWithinTolerance6(amount float64, ceiling float64) bool {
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

