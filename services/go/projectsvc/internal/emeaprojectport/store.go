// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectPortByPortNo returns every emea project port matching the port no.
func (s *Store) FindEmeaProjectPortByPortNo(ctx context.Context, portNo string) ([]EmeaProjectPort, error) {
	const q = `SELECT port_no, project_ref, deductible_amount, gross_weight_kg, cargo_class, remarks
		FROM qnm.emea_project_port WHERE port_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPort
	for rows.Next() {
		var r EmeaProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CargoClass, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPortByCountryCode returns every emea project port matching the country code.
func (s *Store) FindEmeaProjectPortByCountryCode(ctx context.Context, countryCode string) ([]EmeaProjectPort, error) {
	const q = `SELECT port_no, project_ref, deductible_amount, gross_weight_kg, cargo_class, remarks
		FROM qnm.emea_project_port WHERE country_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPortByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPort
	for rows.Next() {
		var r EmeaProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CargoClass, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPortWithinLimit2 reverses emea project port when the surveyor report arrives.
func IsEmeaProjectPortWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaProjectPortWithinAuthority3 extracts emea project port ahead of the audit cut-off.
func IsEmeaProjectPortWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectPortByNetAmount returns every emea project port matching the net amount.
func (s *Store) FindEmeaProjectPortByNetAmount(ctx context.Context, netAmount float64) ([]EmeaProjectPort, error) {
	const q = `SELECT port_no, project_ref, deductible_amount, gross_weight_kg, cargo_class, remarks
		FROM qnm.emea_project_port WHERE net_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPortByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPort
	for rows.Next() {
		var r EmeaProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CargoClass, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPortWithinAuthority4 recalculates emea project port when the vessel changes flag.
func IsEmeaProjectPortWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectPortWithinAppetite2 reports on emea project port before it reaches the ledger.
func IsEmeaProjectPortWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectPortByCreatedBy returns every emea project port matching the created by.
func (s *Store) FindEmeaProjectPortByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectPort, error) {
	const q = `SELECT port_no, project_ref, deductible_amount, gross_weight_kg, cargo_class, remarks
		FROM qnm.emea_project_port WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPortByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPort
	for rows.Next() {
		var r EmeaProjectPort
		if err := rows.Scan(&r.PortNo, &r.ProjectRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CargoClass, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

