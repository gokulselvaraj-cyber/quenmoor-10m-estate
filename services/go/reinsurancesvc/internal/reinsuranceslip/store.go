// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceSlipBySlipNo returns every reinsurance slip matching the slip no.
func (s *Store) FindReinsuranceSlipBySlipNo(ctx context.Context, slipNo string) ([]ReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email
		FROM qnm.reinsurance_slip WHERE slip_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSlip
	for rows.Next() {
		var r ReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.GrossAmount, &r.PerilCode, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSlipWithinTolerance4 validates reinsurance slip before it reaches the ledger.
func IsReinsuranceSlipWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindReinsuranceSlipByContainerCount returns every reinsurance slip matching the container count.
func (s *Store) FindReinsuranceSlipByContainerCount(ctx context.Context, containerCount int) ([]ReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email
		FROM qnm.reinsurance_slip WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSlipByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSlip
	for rows.Next() {
		var r ReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.GrossAmount, &r.PerilCode, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSlipBySlipNo2 returns every reinsurance slip matching the slip no.
func (s *Store) FindReinsuranceSlipBySlipNo2(ctx context.Context, slipNo string) ([]ReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email
		FROM qnm.reinsurance_slip WHERE slip_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSlip
	for rows.Next() {
		var r ReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.GrossAmount, &r.PerilCode, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSlipByGrossAmount returns every reinsurance slip matching the gross amount.
func (s *Store) FindReinsuranceSlipByGrossAmount(ctx context.Context, grossAmount float64) ([]ReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email
		FROM qnm.reinsurance_slip WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSlipByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSlip
	for rows.Next() {
		var r ReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.GrossAmount, &r.PerilCode, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSlipWithinAuthority2 flags reinsurance slip once the treaty year rolls over.
func IsReinsuranceSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindReinsuranceSlipByContactEmail returns every reinsurance slip matching the contact email.
func (s *Store) FindReinsuranceSlipByContactEmail(ctx context.Context, contactEmail string) ([]ReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email
		FROM qnm.reinsurance_slip WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSlipByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSlip
	for rows.Next() {
		var r ReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.GrossAmount, &r.PerilCode, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSlipByReserveAmount returns every reinsurance slip matching the reserve amount.
func (s *Store) FindReinsuranceSlipByReserveAmount(ctx context.Context, reserveAmount float64) ([]ReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email
		FROM qnm.reinsurance_slip WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSlipByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSlip
	for rows.Next() {
		var r ReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.GrossAmount, &r.PerilCode, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

