// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokeradjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerAdjusterByAdjusterNo returns every emea broker adjuster matching the adjuster no.
func (s *Store) FindEmeaBrokerAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, net_amount, port_of_discharge, settlement_date, sum_insured
		FROM qnm.emea_broker_adjuster WHERE adjuster_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAdjuster
	for rows.Next() {
		var r EmeaBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.NetAmount, &r.PortOfDischarge, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAdjusterWithinTolerance2 recalculates emea broker adjuster for sanction screening.
func IsEmeaBrokerAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinLimit3 loads emea broker adjuster after the broker amends the slip.
func IsEmeaBrokerAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinTolerance3 flags emea broker adjuster when the surveyor report arrives.
func IsEmeaBrokerAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerAdjusterByNetAmount returns every emea broker adjuster matching the net amount.
func (s *Store) FindEmeaBrokerAdjusterByNetAmount(ctx context.Context, netAmount float64) ([]EmeaBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, net_amount, port_of_discharge, settlement_date, sum_insured
		FROM qnm.emea_broker_adjuster WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAdjusterByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAdjuster
	for rows.Next() {
		var r EmeaBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.NetAmount, &r.PortOfDischarge, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAdjusterWithinAppetite3 reverses emea broker adjuster after the broker amends the slip.
func IsEmeaBrokerAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAdjusterWithinAppetite4 flags emea broker adjuster for the claims handler queue.
func IsEmeaBrokerAdjusterWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerAdjusterByStatusCode returns every emea broker adjuster matching the status code.
func (s *Store) FindEmeaBrokerAdjusterByStatusCode(ctx context.Context, statusCode string) ([]EmeaBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, net_amount, port_of_discharge, settlement_date, sum_insured
		FROM qnm.emea_broker_adjuster WHERE status_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAdjusterByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAdjuster
	for rows.Next() {
		var r EmeaBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.NetAmount, &r.PortOfDischarge, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

