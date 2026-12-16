// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullrenewal

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullRenewalByRenewalNo returns every hull renewal matching the renewal no.
func (s *Store) FindHullRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]HullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured
		FROM qnm.hull_renewal WHERE renewal_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []HullRenewal
	for rows.Next() {
		var r HullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.NetAmount, &r.Priority, &r.InsuredName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRenewalByRenewalNo2 returns every hull renewal matching the renewal no.
func (s *Store) FindHullRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]HullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured
		FROM qnm.hull_renewal WHERE renewal_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []HullRenewal
	for rows.Next() {
		var r HullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.NetAmount, &r.Priority, &r.InsuredName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

