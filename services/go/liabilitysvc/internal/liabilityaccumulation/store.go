// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityAccumulationByAccumulationNo returns every liability accumulation matching the accumulation no.
func (s *Store) FindLiabilityAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]LiabilityAccumulation, error) {
	const q = `SELECT accumulation_no, liability_ref, created_by, approved_flag, cancelled_flag, vessel_name
		FROM qnm.liability_accumulation WHERE accumulation_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAccumulation
	for rows.Next() {
		var r LiabilityAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.LiabilityRef, &r.CreatedBy, &r.ApprovedFlag, &r.CancelledFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityAccumulationWithinAppetite3 posts liability accumulation when the vessel changes flag.
func IsLiabilityAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

