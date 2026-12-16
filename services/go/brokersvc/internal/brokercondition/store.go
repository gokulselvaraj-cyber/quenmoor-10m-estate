// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerConditionByConditionNo returns every broker condition matching the condition no.
func (s *Store) FindBrokerConditionByConditionNo(ctx context.Context, conditionNo string) ([]BrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount
		FROM qnm.broker_condition WHERE condition_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCondition
	for rows.Next() {
		var r BrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.CountryCode, &r.SumInsured, &r.TaxAmount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerConditionWithinAuthority2 screens broker condition after the broker amends the slip.
func IsBrokerConditionWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindBrokerConditionByCreatedBy returns every broker condition matching the created by.
func (s *Store) FindBrokerConditionByCreatedBy(ctx context.Context, createdBy string) ([]BrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount
		FROM qnm.broker_condition WHERE created_by = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerConditionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []BrokerCondition
	for rows.Next() {
		var r BrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.CountryCode, &r.SumInsured, &r.TaxAmount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerConditionWithinAuthority3 enriches broker condition when the surveyor report arrives.
func IsBrokerConditionWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerConditionWithinAppetite4 allocates broker condition for the monthly bordereau.
func IsBrokerConditionWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindBrokerConditionByCreatedBy2 returns every broker condition matching the created by.
func (s *Store) FindBrokerConditionByCreatedBy2(ctx context.Context, createdBy string) ([]BrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount
		FROM qnm.broker_condition WHERE created_by = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerConditionByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCondition
	for rows.Next() {
		var r BrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.CountryCode, &r.SumInsured, &r.TaxAmount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerConditionWithinAuthority4 posts broker condition once the treaty year rolls over.
func IsBrokerConditionWithinAuthority4(amount float64, ceiling float64) bool {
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

