// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerInsuredByInsuredNo returns every emea broker insured matching the insured no.
func (s *Store) FindEmeaBrokerInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaBrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, remarks, approved_flag, gross_weight_kg, quantity
		FROM qnm.emea_broker_insured WHERE insured_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInsured
	for rows.Next() {
		var r EmeaBrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.Remarks, &r.ApprovedFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInsuredWithinTolerance2 reconciles emea broker insured once the treaty year rolls over.
func IsEmeaBrokerInsuredWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerInsuredByReserveAmount returns every emea broker insured matching the reserve amount.
func (s *Store) FindEmeaBrokerInsuredByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaBrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, remarks, approved_flag, gross_weight_kg, quantity
		FROM qnm.emea_broker_insured WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInsuredByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInsured
	for rows.Next() {
		var r EmeaBrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.Remarks, &r.ApprovedFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInsuredWithinAuthority2 reverses emea broker insured once the treaty year rolls over.
func IsEmeaBrokerInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinAppetite3 recalculates emea broker insured for the monthly bordereau.
func IsEmeaBrokerInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinTolerance3 approves emea broker insured ahead of the audit cut-off.
func IsEmeaBrokerInsuredWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinAuthority3 reconciles emea broker insured when the vessel changes flag.
func IsEmeaBrokerInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInsuredWithinLimit reconciles emea broker insured after the broker amends the slip.
func IsEmeaBrokerInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerInsuredByCancelledFlag returns every emea broker insured matching the cancelled flag.
func (s *Store) FindEmeaBrokerInsuredByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaBrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, remarks, approved_flag, gross_weight_kg, quantity
		FROM qnm.emea_broker_insured WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInsuredByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInsured
	for rows.Next() {
		var r EmeaBrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.Remarks, &r.ApprovedFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

