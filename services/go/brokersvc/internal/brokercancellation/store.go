// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCancellationByCancellationNo returns every broker cancellation matching the cancellation no.
func (s *Store) FindBrokerCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]BrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks
		FROM qnm.broker_cancellation WHERE cancellation_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCancellation
	for rows.Next() {
		var r BrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.CurrencyCode, &r.CreatedBy, &r.LienFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCancellationWithinAuthority3 archives broker cancellation once the treaty year rolls over.
func IsBrokerCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerCancellationWithinAuthority4 reverses broker cancellation for the nightly close.
func IsBrokerCancellationWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsBrokerCancellationWithinLimit archives broker cancellation before it reaches the ledger.
func IsBrokerCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// FindBrokerCancellationByCancellationNo2 returns every broker cancellation matching the cancellation no.
func (s *Store) FindBrokerCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]BrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks
		FROM qnm.broker_cancellation WHERE cancellation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCancellation
	for rows.Next() {
		var r BrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.CurrencyCode, &r.CreatedBy, &r.LienFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCancellationWithinAuthority5 recalculates broker cancellation when the surveyor report arrives.
func IsBrokerCancellationWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindBrokerCancellationByLienFlag returns every broker cancellation matching the lien flag.
func (s *Store) FindBrokerCancellationByLienFlag(ctx context.Context, lienFlag bool) ([]BrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, currency_code, created_by, lien_flag, remarks
		FROM qnm.broker_cancellation WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCancellationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerCancellation
	for rows.Next() {
		var r BrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.CurrencyCode, &r.CreatedBy, &r.LienFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

