// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineBinderByBinderNo returns every emea marine binder matching the binder no.
func (s *Store) FindEmeaMarineBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaMarineBinder, error) {
	const q = `SELECT binder_no, marine_ref, broker_ref, updated_ts, sum_insured, effective_date
		FROM qnm.emea_marine_binder WHERE binder_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineBinder
	for rows.Next() {
		var r EmeaMarineBinder
		if err := rows.Scan(&r.BinderNo, &r.MarineRef, &r.BrokerRef, &r.UpdatedTs, &r.SumInsured, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineBinderWithinAppetite4 approves emea marine binder for the nightly close.
func IsEmeaMarineBinderWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineBinderByExpiryDate returns every emea marine binder matching the expiry date.
func (s *Store) FindEmeaMarineBinderByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaMarineBinder, error) {
	const q = `SELECT binder_no, marine_ref, broker_ref, updated_ts, sum_insured, effective_date
		FROM qnm.emea_marine_binder WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineBinderByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineBinder
	for rows.Next() {
		var r EmeaMarineBinder
		if err := rows.Scan(&r.BinderNo, &r.MarineRef, &r.BrokerRef, &r.UpdatedTs, &r.SumInsured, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineBinderByExpiryDate2 returns every emea marine binder matching the expiry date.
func (s *Store) FindEmeaMarineBinderByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaMarineBinder, error) {
	const q = `SELECT binder_no, marine_ref, broker_ref, updated_ts, sum_insured, effective_date
		FROM qnm.emea_marine_binder WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineBinderByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineBinder
	for rows.Next() {
		var r EmeaMarineBinder
		if err := rows.Scan(&r.BinderNo, &r.MarineRef, &r.BrokerRef, &r.UpdatedTs, &r.SumInsured, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineBinderWithinAuthority2 allocates emea marine binder when the vessel changes flag.
func IsEmeaMarineBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinAppetite5 reverses emea marine binder when the vessel changes flag.
func IsEmeaMarineBinderWithinAppetite5(amount float64, ceiling float64) bool {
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

