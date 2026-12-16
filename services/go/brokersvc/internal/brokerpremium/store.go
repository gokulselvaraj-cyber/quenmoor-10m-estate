// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerPremiumByPremiumNo returns every broker premium matching the premium no.
func (s *Store) FindBrokerPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]BrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, peril_code, created_by, priority, insured_name
		FROM qnm.broker_premium WHERE premium_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerPremium
	for rows.Next() {
		var r BrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.PerilCode, &r.CreatedBy, &r.Priority, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPremiumWithinTolerance6 screens broker premium after the broker amends the slip.
func IsBrokerPremiumWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindBrokerPremiumBySumInsured returns every broker premium matching the sum insured.
func (s *Store) FindBrokerPremiumBySumInsured(ctx context.Context, sumInsured float64) ([]BrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, peril_code, created_by, priority, insured_name
		FROM qnm.broker_premium WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPremiumBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []BrokerPremium
	for rows.Next() {
		var r BrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.PerilCode, &r.CreatedBy, &r.Priority, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

