// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerDeductibleByDeductibleNo returns every emea broker deductible matching the deductible no.
func (s *Store) FindEmeaBrokerDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaBrokerDeductible, error) {
	const q = `SELECT deductible_no, broker_ref, quantity, port_of_loading, cancelled_flag, lien_flag
		FROM qnm.emea_broker_deductible WHERE deductible_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDeductible
	for rows.Next() {
		var r EmeaBrokerDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.BrokerRef, &r.Quantity, &r.PortOfLoading, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerDeductibleWithinAuthority3 reports on emea broker deductible after the broker amends the slip.
func IsEmeaBrokerDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerDeductibleByTaxAmount returns every emea broker deductible matching the tax amount.
func (s *Store) FindEmeaBrokerDeductibleByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaBrokerDeductible, error) {
	const q = `SELECT deductible_no, broker_ref, quantity, port_of_loading, cancelled_flag, lien_flag
		FROM qnm.emea_broker_deductible WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDeductibleByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDeductible
	for rows.Next() {
		var r EmeaBrokerDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.BrokerRef, &r.Quantity, &r.PortOfLoading, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerDeductibleByApprovedFlag returns every emea broker deductible matching the approved flag.
func (s *Store) FindEmeaBrokerDeductibleByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaBrokerDeductible, error) {
	const q = `SELECT deductible_no, broker_ref, quantity, port_of_loading, cancelled_flag, lien_flag
		FROM qnm.emea_broker_deductible WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDeductibleByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDeductible
	for rows.Next() {
		var r EmeaBrokerDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.BrokerRef, &r.Quantity, &r.PortOfLoading, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

