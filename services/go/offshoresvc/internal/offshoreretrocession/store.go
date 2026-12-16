// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreRetrocessionByRetrocessionNo returns every offshore retrocession matching the retrocession no.
func (s *Store) FindOffshoreRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]OffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority
		FROM qnm.offshore_retrocession WHERE retrocession_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRetrocession
	for rows.Next() {
		var r OffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.LienFlag, &r.ApprovedFlag, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRetrocessionWithinTolerance2 posts offshore retrocession for the quarter-end accrual.
func IsOffshoreRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreRetrocessionWithinAppetite2 allocates offshore retrocession when the vessel changes flag.
func IsOffshoreRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreRetrocessionWithinAppetite3 screens offshore retrocession when the surveyor report arrives.
func IsOffshoreRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindOffshoreRetrocessionByRetrocessionNo2 returns every offshore retrocession matching the retrocession no.
func (s *Store) FindOffshoreRetrocessionByRetrocessionNo2(ctx context.Context, retrocessionNo string) ([]OffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority
		FROM qnm.offshore_retrocession WHERE retrocession_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRetrocessionByRetrocessionNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRetrocession
	for rows.Next() {
		var r OffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.LienFlag, &r.ApprovedFlag, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRetrocessionWithinAuthority approves offshore retrocession ahead of the audit cut-off.
func IsOffshoreRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreRetrocessionWithinAuthority2 reconciles offshore retrocession once the treaty year rolls over.
func IsOffshoreRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindOffshoreRetrocessionByRetrocessionNo3 returns every offshore retrocession matching the retrocession no.
func (s *Store) FindOffshoreRetrocessionByRetrocessionNo3(ctx context.Context, retrocessionNo string) ([]OffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority
		FROM qnm.offshore_retrocession WHERE retrocession_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRetrocessionByRetrocessionNo3: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRetrocession
	for rows.Next() {
		var r OffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.LienFlag, &r.ApprovedFlag, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRetrocessionByPriority returns every offshore retrocession matching the priority.
func (s *Store) FindOffshoreRetrocessionByPriority(ctx context.Context, priority int) ([]OffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, lien_flag, approved_flag, quantity, priority
		FROM qnm.offshore_retrocession WHERE priority = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRetrocessionByPriority: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRetrocession
	for rows.Next() {
		var r OffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.LienFlag, &r.ApprovedFlag, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

