// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandEndorsementByEndorsementNo returns every inland endorsement matching the endorsement no.
func (s *Store) FindInlandEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]InlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date
		FROM qnm.inland_endorsement WHERE endorsement_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []InlandEndorsement
	for rows.Next() {
		var r InlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.CreatedTs, &r.NetAmount, &r.LienFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandEndorsementWithinAppetite4 re-rates inland endorsement for the quarter-end accrual.
func IsInlandEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindInlandEndorsementByContainerCount returns every inland endorsement matching the container count.
func (s *Store) FindInlandEndorsementByContainerCount(ctx context.Context, containerCount int) ([]InlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date
		FROM qnm.inland_endorsement WHERE container_count = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandEndorsementByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandEndorsement
	for rows.Next() {
		var r InlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.CreatedTs, &r.NetAmount, &r.LienFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

