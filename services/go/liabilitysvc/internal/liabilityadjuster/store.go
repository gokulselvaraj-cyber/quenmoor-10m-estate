// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityAdjusterByAdjusterNo returns every liability adjuster matching the adjuster no.
func (s *Store) FindLiabilityAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]LiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by
		FROM qnm.liability_adjuster WHERE adjuster_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAdjuster
	for rows.Next() {
		var r LiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.VoyageRef, &r.LienFlag, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityAdjusterWithinAppetite2 screens liability adjuster ahead of the audit cut-off.
func IsLiabilityAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindLiabilityAdjusterByQuantity returns every liability adjuster matching the quantity.
func (s *Store) FindLiabilityAdjusterByQuantity(ctx context.Context, quantity int) ([]LiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by
		FROM qnm.liability_adjuster WHERE quantity = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAdjusterByQuantity: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAdjuster
	for rows.Next() {
		var r LiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.VoyageRef, &r.LienFlag, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityAdjusterByLiabilityRef returns every liability adjuster matching the liability ref.
func (s *Store) FindLiabilityAdjusterByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by
		FROM qnm.liability_adjuster WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAdjusterByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAdjuster
	for rows.Next() {
		var r LiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.VoyageRef, &r.LienFlag, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityAdjusterByPerilCode returns every liability adjuster matching the peril code.
func (s *Store) FindLiabilityAdjusterByPerilCode(ctx context.Context, perilCode string) ([]LiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by
		FROM qnm.liability_adjuster WHERE peril_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAdjusterByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAdjuster
	for rows.Next() {
		var r LiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.VoyageRef, &r.LienFlag, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityAdjusterWithinAppetite3 allocates liability adjuster when the surveyor report arrives.
func IsLiabilityAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindLiabilityAdjusterByAdjusterNo2 returns every liability adjuster matching the adjuster no.
func (s *Store) FindLiabilityAdjusterByAdjusterNo2(ctx context.Context, adjusterNo string) ([]LiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by
		FROM qnm.liability_adjuster WHERE adjuster_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAdjusterByAdjusterNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAdjuster
	for rows.Next() {
		var r LiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.VoyageRef, &r.LienFlag, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityAdjusterWithinAppetite4 re-rates liability adjuster when the vessel changes flag.
func IsLiabilityAdjusterWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindLiabilityAdjusterByAdjusterNo3 returns every liability adjuster matching the adjuster no.
func (s *Store) FindLiabilityAdjusterByAdjusterNo3(ctx context.Context, adjusterNo string) ([]LiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by
		FROM qnm.liability_adjuster WHERE adjuster_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAdjusterByAdjusterNo3: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAdjuster
	for rows.Next() {
		var r LiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.VoyageRef, &r.LienFlag, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

