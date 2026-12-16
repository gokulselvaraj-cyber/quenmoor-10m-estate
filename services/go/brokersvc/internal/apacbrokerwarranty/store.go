// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac broker warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerWarrantyByWarrantyNo returns every apac broker warranty matching the warranty no.
func (s *Store) FindApacBrokerWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]ApacBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, sum_insured, settlement_date, created_ts, container_count
		FROM qnm.apac_broker_warranty WHERE warranty_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerWarranty
	for rows.Next() {
		var r ApacBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.SumInsured, &r.SettlementDate, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerWarrantyWithinAppetite3 reverses apac broker warranty before it reaches the ledger.
func IsApacBrokerWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacBrokerWarrantyWithinLimit loads apac broker warranty when the vessel changes flag.
func IsApacBrokerWarrantyWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacBrokerWarrantyWithinLimit2 re-rates apac broker warranty when the surveyor report arrives.
func IsApacBrokerWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacBrokerWarrantyByCreatedTs returns every apac broker warranty matching the created ts.
func (s *Store) FindApacBrokerWarrantyByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, sum_insured, settlement_date, created_ts, container_count
		FROM qnm.apac_broker_warranty WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerWarrantyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerWarranty
	for rows.Next() {
		var r ApacBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.SumInsured, &r.SettlementDate, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerWarrantyWithinAuthority2 posts apac broker warranty for the nightly close.
func IsApacBrokerWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

