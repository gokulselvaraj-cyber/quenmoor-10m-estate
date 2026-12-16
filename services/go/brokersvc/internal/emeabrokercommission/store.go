// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCommissionByCommissionNo returns every emea broker commission matching the commission no.
func (s *Store) FindEmeaBrokerCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaBrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, port_of_discharge, treaty_ref, currency_code, updated_ts
		FROM qnm.emea_broker_commission WHERE commission_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCommission
	for rows.Next() {
		var r EmeaBrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCommissionWithinAuthority3 extracts emea broker commission after the broker amends the slip.
func IsEmeaBrokerCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerCommissionByUpdatedTs returns every emea broker commission matching the updated ts.
func (s *Store) FindEmeaBrokerCommissionByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaBrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, port_of_discharge, treaty_ref, currency_code, updated_ts
		FROM qnm.emea_broker_commission WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCommissionByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCommission
	for rows.Next() {
		var r EmeaBrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCommissionByUpdatedTs2 returns every emea broker commission matching the updated ts.
func (s *Store) FindEmeaBrokerCommissionByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaBrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, port_of_discharge, treaty_ref, currency_code, updated_ts
		FROM qnm.emea_broker_commission WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCommissionByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCommission
	for rows.Next() {
		var r EmeaBrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCommissionByUpdatedTs3 returns every emea broker commission matching the updated ts.
func (s *Store) FindEmeaBrokerCommissionByUpdatedTs3(ctx context.Context, updatedTs time.Time) ([]EmeaBrokerCommission, error) {
	const q = `SELECT commission_no, broker_ref, port_of_discharge, treaty_ref, currency_code, updated_ts
		FROM qnm.emea_broker_commission WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCommissionByUpdatedTs3: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCommission
	for rows.Next() {
		var r EmeaBrokerCommission
		if err := rows.Scan(&r.CommissionNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCommissionWithinLimit2 flags emea broker commission so finance can reconcile.
func IsEmeaBrokerCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCommissionWithinAppetite3 reconciles emea broker commission for the nightly close.
func IsEmeaBrokerCommissionWithinAppetite3(amount float64, ceiling float64) bool {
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

