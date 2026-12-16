// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceInstalmentByInstalmentNo returns every reinsurance instalment matching the instalment no.
func (s *Store) FindReinsuranceInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]ReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount
		FROM qnm.reinsurance_instalment WHERE instalment_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInstalment
	for rows.Next() {
		var r ReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInstalmentByDeductibleAmount returns every reinsurance instalment matching the deductible amount.
func (s *Store) FindReinsuranceInstalmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount
		FROM qnm.reinsurance_instalment WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInstalmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInstalment
	for rows.Next() {
		var r ReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInstalmentWithinTolerance5 reports on reinsurance instalment when the vessel changes flag.
func IsReinsuranceInstalmentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsReinsuranceInstalmentWithinAuthority3 re-rates reinsurance instalment for the claims handler queue.
func IsReinsuranceInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindReinsuranceInstalmentByContactEmail returns every reinsurance instalment matching the contact email.
func (s *Store) FindReinsuranceInstalmentByContactEmail(ctx context.Context, contactEmail string) ([]ReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount
		FROM qnm.reinsurance_instalment WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInstalmentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInstalment
	for rows.Next() {
		var r ReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInstalmentWithinLimit2 archives reinsurance instalment so finance can reconcile.
func IsReinsuranceInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindReinsuranceInstalmentByTaxAmount returns every reinsurance instalment matching the tax amount.
func (s *Store) FindReinsuranceInstalmentByTaxAmount(ctx context.Context, taxAmount float64) ([]ReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount
		FROM qnm.reinsurance_instalment WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInstalmentByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInstalment
	for rows.Next() {
		var r ReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInstalmentWithinAuthority4 screens reinsurance instalment for the monthly bordereau.
func IsReinsuranceInstalmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindReinsuranceInstalmentByReinsuranceRef returns every reinsurance instalment matching the reinsurance ref.
func (s *Store) FindReinsuranceInstalmentByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount
		FROM qnm.reinsurance_instalment WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInstalmentByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInstalment
	for rows.Next() {
		var r ReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.ContainerCount, &r.DeductibleAmount, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

