// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityVoyageByVoyageNo returns every liability voyage matching the voyage no.
func (s *Store) FindLiabilityVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]LiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount
		FROM qnm.liability_voyage WHERE voyage_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVoyage
	for rows.Next() {
		var r LiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.CreatedBy, &r.ContainerCount, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityVoyageWithinAuthority3 allocates liability voyage ahead of the audit cut-off.
func IsLiabilityVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityVoyageWithinLimit2 recalculates liability voyage for the claims handler queue.
func IsLiabilityVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityVoyageWithinAuthority4 approves liability voyage when the surveyor report arrives.
func IsLiabilityVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsLiabilityVoyageWithinAuthority5 posts liability voyage when the surveyor report arrives.
func IsLiabilityVoyageWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindLiabilityVoyageByCreatedBy returns every liability voyage matching the created by.
func (s *Store) FindLiabilityVoyageByCreatedBy(ctx context.Context, createdBy string) ([]LiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount
		FROM qnm.liability_voyage WHERE created_by = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVoyageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVoyage
	for rows.Next() {
		var r LiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.CreatedBy, &r.ContainerCount, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityVoyageByUpdatedTs returns every liability voyage matching the updated ts.
func (s *Store) FindLiabilityVoyageByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]LiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount
		FROM qnm.liability_voyage WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVoyageByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVoyage
	for rows.Next() {
		var r LiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.CreatedBy, &r.ContainerCount, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityVoyageByVoyageNo2 returns every liability voyage matching the voyage no.
func (s *Store) FindLiabilityVoyageByVoyageNo2(ctx context.Context, voyageNo string) ([]LiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount
		FROM qnm.liability_voyage WHERE voyage_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVoyageByVoyageNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVoyage
	for rows.Next() {
		var r LiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.CreatedBy, &r.ContainerCount, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityVoyageWithinAppetite2 reverses liability voyage so finance can reconcile.
func IsLiabilityVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

