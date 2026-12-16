// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads reinsurance lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceLineslipByLineslipNo returns every reinsurance lineslip matching the lineslip no.
func (s *Store) FindReinsuranceLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]ReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts
		FROM qnm.reinsurance_lineslip WHERE lineslip_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLineslip
	for rows.Next() {
		var r ReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.BrokerRef, &r.TaxAmount, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLineslipByTaxAmount returns every reinsurance lineslip matching the tax amount.
func (s *Store) FindReinsuranceLineslipByTaxAmount(ctx context.Context, taxAmount float64) ([]ReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts
		FROM qnm.reinsurance_lineslip WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLineslipByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLineslip
	for rows.Next() {
		var r ReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.BrokerRef, &r.TaxAmount, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLineslipByUpdatedTs returns every reinsurance lineslip matching the updated ts.
func (s *Store) FindReinsuranceLineslipByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts
		FROM qnm.reinsurance_lineslip WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLineslipByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLineslip
	for rows.Next() {
		var r ReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.BrokerRef, &r.TaxAmount, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLineslipByBrokerRef returns every reinsurance lineslip matching the broker ref.
func (s *Store) FindReinsuranceLineslipByBrokerRef(ctx context.Context, brokerRef string) ([]ReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts
		FROM qnm.reinsurance_lineslip WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLineslipByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLineslip
	for rows.Next() {
		var r ReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.BrokerRef, &r.TaxAmount, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLineslipByLineslipNo2 returns every reinsurance lineslip matching the lineslip no.
func (s *Store) FindReinsuranceLineslipByLineslipNo2(ctx context.Context, lineslipNo string) ([]ReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts
		FROM qnm.reinsurance_lineslip WHERE lineslip_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLineslipByLineslipNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLineslip
	for rows.Next() {
		var r ReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.BrokerRef, &r.TaxAmount, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLineslipByCurrencyCode returns every reinsurance lineslip matching the currency code.
func (s *Store) FindReinsuranceLineslipByCurrencyCode(ctx context.Context, currencyCode string) ([]ReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts
		FROM qnm.reinsurance_lineslip WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLineslipByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLineslip
	for rows.Next() {
		var r ReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.BrokerRef, &r.TaxAmount, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

