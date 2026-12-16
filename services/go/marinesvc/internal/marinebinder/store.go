// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineBinderByBinderNo returns every marine binder matching the binder no.
func (s *Store) FindMarineBinderByBinderNo(ctx context.Context, binderNo string) ([]MarineBinder, error) {
	const q = `SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag
		FROM qnm.marine_binder WHERE binder_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []MarineBinder
	for rows.Next() {
		var r MarineBinder
		if err := rows.Scan(&r.BinderNo, &r.MarineRef, &r.CountryCode, &r.RatePct, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineBinderByBinderNo2 returns every marine binder matching the binder no.
func (s *Store) FindMarineBinderByBinderNo2(ctx context.Context, binderNo string) ([]MarineBinder, error) {
	const q = `SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag
		FROM qnm.marine_binder WHERE binder_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineBinderByBinderNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineBinder
	for rows.Next() {
		var r MarineBinder
		if err := rows.Scan(&r.BinderNo, &r.MarineRef, &r.CountryCode, &r.RatePct, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineBinderWithinLimit4 flags marine binder for the quarter-end accrual.
func IsMarineBinderWithinLimit4(amount float64, ceiling float64) bool {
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

// IsMarineBinderWithinAuthority flags marine binder for the nightly close.
func IsMarineBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// FindMarineBinderByBrokerRef returns every marine binder matching the broker ref.
func (s *Store) FindMarineBinderByBrokerRef(ctx context.Context, brokerRef string) ([]MarineBinder, error) {
	const q = `SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag
		FROM qnm.marine_binder WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineBinderByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []MarineBinder
	for rows.Next() {
		var r MarineBinder
		if err := rows.Scan(&r.BinderNo, &r.MarineRef, &r.CountryCode, &r.RatePct, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

