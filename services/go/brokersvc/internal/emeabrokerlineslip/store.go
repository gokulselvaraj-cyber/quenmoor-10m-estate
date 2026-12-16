// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerLineslipByLineslipNo returns every emea broker lineslip matching the lineslip no.
func (s *Store) FindEmeaBrokerLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, insured_name, status_code, deductible_amount, reserve_amount
		FROM qnm.emea_broker_lineslip WHERE lineslip_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLineslip
	for rows.Next() {
		var r EmeaBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.InsuredName, &r.StatusCode, &r.DeductibleAmount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerLineslipWithinTolerance3 re-rates emea broker lineslip when the surveyor report arrives.
func IsEmeaBrokerLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerLineslipByCreatedTs returns every emea broker lineslip matching the created ts.
func (s *Store) FindEmeaBrokerLineslipByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaBrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, insured_name, status_code, deductible_amount, reserve_amount
		FROM qnm.emea_broker_lineslip WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLineslipByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLineslip
	for rows.Next() {
		var r EmeaBrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.InsuredName, &r.StatusCode, &r.DeductibleAmount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerLineslipWithinAuthority3 screens emea broker lineslip before it reaches the ledger.
func IsEmeaBrokerLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

