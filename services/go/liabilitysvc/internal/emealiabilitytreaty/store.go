// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitytreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityTreatyByTreatyNo returns every emea liability treaty matching the treaty no.
func (s *Store) FindEmeaLiabilityTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaLiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, approved_flag, created_by, port_of_loading, updated_ts
		FROM qnm.emea_liability_treaty WHERE treaty_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTreaty
	for rows.Next() {
		var r EmeaLiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.ApprovedFlag, &r.CreatedBy, &r.PortOfLoading, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityTreatyByContainerCount returns every emea liability treaty matching the container count.
func (s *Store) FindEmeaLiabilityTreatyByContainerCount(ctx context.Context, containerCount int) ([]EmeaLiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, approved_flag, created_by, port_of_loading, updated_ts
		FROM qnm.emea_liability_treaty WHERE container_count = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTreatyByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTreaty
	for rows.Next() {
		var r EmeaLiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.ApprovedFlag, &r.CreatedBy, &r.PortOfLoading, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityTreatyByTreatyNo2 returns every emea liability treaty matching the treaty no.
func (s *Store) FindEmeaLiabilityTreatyByTreatyNo2(ctx context.Context, treatyNo string) ([]EmeaLiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, approved_flag, created_by, port_of_loading, updated_ts
		FROM qnm.emea_liability_treaty WHERE treaty_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTreatyByTreatyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTreaty
	for rows.Next() {
		var r EmeaLiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.ApprovedFlag, &r.CreatedBy, &r.PortOfLoading, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityTreatyByTreatyNo3 returns every emea liability treaty matching the treaty no.
func (s *Store) FindEmeaLiabilityTreatyByTreatyNo3(ctx context.Context, treatyNo string) ([]EmeaLiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, approved_flag, created_by, port_of_loading, updated_ts
		FROM qnm.emea_liability_treaty WHERE treaty_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTreatyByTreatyNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTreaty
	for rows.Next() {
		var r EmeaLiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.ApprovedFlag, &r.CreatedBy, &r.PortOfLoading, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityTreatyByContainerCount2 returns every emea liability treaty matching the container count.
func (s *Store) FindEmeaLiabilityTreatyByContainerCount2(ctx context.Context, containerCount int) ([]EmeaLiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, approved_flag, created_by, port_of_loading, updated_ts
		FROM qnm.emea_liability_treaty WHERE container_count = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityTreatyByContainerCount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityTreaty
	for rows.Next() {
		var r EmeaLiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.ApprovedFlag, &r.CreatedBy, &r.PortOfLoading, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityTreatyWithinAppetite4 posts emea liability treaty when the surveyor report arrives.
func IsEmeaLiabilityTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinAppetite5 flags emea liability treaty for the quarter-end accrual.
func IsEmeaLiabilityTreatyWithinAppetite5(amount float64, ceiling float64) bool {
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

