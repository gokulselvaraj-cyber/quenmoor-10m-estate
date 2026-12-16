// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectInsuredByInsuredNo returns every project insured matching the insured no.
func (s *Store) FindProjectInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]ProjectInsured, error) {
	const q = `SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount
		FROM qnm.project_insured WHERE insured_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectInsured
	for rows.Next() {
		var r ProjectInsured
		if err := rows.Scan(&r.InsuredNo, &r.ProjectRef, &r.PortOfDischarge, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectInsuredWithinTolerance3 allocates project insured for the nightly close.
func IsProjectInsuredWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectInsuredWithinAuthority4 extracts project insured ahead of the audit cut-off.
func IsProjectInsuredWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectInsuredWithinLimit3 validates project insured before it reaches the ledger.
func IsProjectInsuredWithinLimit3(amount float64, ceiling float64) bool {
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

// FindProjectInsuredByNetAmount returns every project insured matching the net amount.
func (s *Store) FindProjectInsuredByNetAmount(ctx context.Context, netAmount float64) ([]ProjectInsured, error) {
	const q = `SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount
		FROM qnm.project_insured WHERE net_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInsuredByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectInsured
	for rows.Next() {
		var r ProjectInsured
		if err := rows.Scan(&r.InsuredNo, &r.ProjectRef, &r.PortOfDischarge, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectInsuredByPortOfDischarge returns every project insured matching the port of discharge.
func (s *Store) FindProjectInsuredByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ProjectInsured, error) {
	const q = `SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount
		FROM qnm.project_insured WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInsuredByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ProjectInsured
	for rows.Next() {
		var r ProjectInsured
		if err := rows.Scan(&r.InsuredNo, &r.ProjectRef, &r.PortOfDischarge, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectInsuredWithinTolerance4 extracts project insured once the treaty year rolls over.
func IsProjectInsuredWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsProjectInsuredWithinAuthority5 re-rates project insured so finance can reconcile.
func IsProjectInsuredWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsProjectInsuredWithinAppetite4 validates project insured for sanction screening.
func IsProjectInsuredWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindProjectInsuredByProjectRef returns every project insured matching the project ref.
func (s *Store) FindProjectInsuredByProjectRef(ctx context.Context, projectRef string) ([]ProjectInsured, error) {
	const q = `SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount
		FROM qnm.project_insured WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInsuredByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectInsured
	for rows.Next() {
		var r ProjectInsured
		if err := rows.Scan(&r.InsuredNo, &r.ProjectRef, &r.PortOfDischarge, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

