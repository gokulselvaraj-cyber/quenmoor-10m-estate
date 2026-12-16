// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityRetrocessionByRetrocessionNo returns every liability retrocession matching the retrocession no.
func (s *Store) FindLiabilityRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]LiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, container_count, sum_insured, insured_name, gross_amount
		FROM qnm.liability_retrocession WHERE retrocession_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRetrocession
	for rows.Next() {
		var r LiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.ContainerCount, &r.SumInsured, &r.InsuredName, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRetrocessionByNetAmount returns every liability retrocession matching the net amount.
func (s *Store) FindLiabilityRetrocessionByNetAmount(ctx context.Context, netAmount float64) ([]LiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, container_count, sum_insured, insured_name, gross_amount
		FROM qnm.liability_retrocession WHERE net_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRetrocessionByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRetrocession
	for rows.Next() {
		var r LiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.ContainerCount, &r.SumInsured, &r.InsuredName, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRetrocessionWithinAppetite3 re-rates liability retrocession when the vessel changes flag.
func IsLiabilityRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

