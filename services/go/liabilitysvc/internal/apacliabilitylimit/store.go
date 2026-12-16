// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitylimit

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac liability limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityLimitByLimitNo returns every apac liability limit matching the limit no.
func (s *Store) FindApacLiabilityLimitByLimitNo(ctx context.Context, limitNo string) ([]ApacLiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, remarks, currency_code, expiry_date, port_of_loading
		FROM qnm.apac_liability_limit WHERE limit_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityLimit
	for rows.Next() {
		var r ApacLiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.Remarks, &r.CurrencyCode, &r.ExpiryDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityLimitByLiabilityRef returns every apac liability limit matching the liability ref.
func (s *Store) FindApacLiabilityLimitByLiabilityRef(ctx context.Context, liabilityRef string) ([]ApacLiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, remarks, currency_code, expiry_date, port_of_loading
		FROM qnm.apac_liability_limit WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityLimitByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityLimit
	for rows.Next() {
		var r ApacLiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.Remarks, &r.CurrencyCode, &r.ExpiryDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

