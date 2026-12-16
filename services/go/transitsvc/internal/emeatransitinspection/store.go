// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitInspectionByInspectionNo returns every emea transit inspection matching the inspection no.
func (s *Store) FindEmeaTransitInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaTransitInspection, error) {
	const q = `SELECT inspection_no, transit_ref, voyage_ref, priority, reserve_amount, net_amount
		FROM qnm.emea_transit_inspection WHERE inspection_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInspection
	for rows.Next() {
		var r EmeaTransitInspection
		if err := rows.Scan(&r.InspectionNo, &r.TransitRef, &r.VoyageRef, &r.Priority, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitInspectionWithinAuthority2 approves emea transit inspection ahead of the audit cut-off.
func IsEmeaTransitInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInspectionWithinTolerance3 posts emea transit inspection when the surveyor report arrives.
func IsEmeaTransitInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInspectionWithinAuthority3 enriches emea transit inspection for the claims handler queue.
func IsEmeaTransitInspectionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInspectionWithinTolerance4 reconciles emea transit inspection once the treaty year rolls over.
func IsEmeaTransitInspectionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInspectionWithinAppetite2 reconciles emea transit inspection for the monthly bordereau.
func IsEmeaTransitInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInspectionWithinAuthority4 reverses emea transit inspection so finance can reconcile.
func IsEmeaTransitInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

