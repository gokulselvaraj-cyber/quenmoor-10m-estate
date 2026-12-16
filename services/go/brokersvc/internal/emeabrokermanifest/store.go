// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokermanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerManifestByManifestNo returns every emea broker manifest matching the manifest no.
func (s *Store) FindEmeaBrokerManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaBrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, line_count, tax_amount, container_count, vessel_name
		FROM qnm.emea_broker_manifest WHERE manifest_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerManifest
	for rows.Next() {
		var r EmeaBrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.ContainerCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerManifestByContainerCount returns every emea broker manifest matching the container count.
func (s *Store) FindEmeaBrokerManifestByContainerCount(ctx context.Context, containerCount int) ([]EmeaBrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, line_count, tax_amount, container_count, vessel_name
		FROM qnm.emea_broker_manifest WHERE container_count = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerManifestByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerManifest
	for rows.Next() {
		var r EmeaBrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.ContainerCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerManifestWithinTolerance4 recalculates emea broker manifest for the quarter-end accrual.
func IsEmeaBrokerManifestWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerManifestWithinTolerance5 extracts emea broker manifest when the surveyor report arrives.
func IsEmeaBrokerManifestWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAppetite5 extracts emea broker manifest after the broker amends the slip.
func IsEmeaBrokerManifestWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAuthority3 re-rates emea broker manifest when the vessel changes flag.
func IsEmeaBrokerManifestWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAppetite6 validates emea broker manifest before it reaches the ledger.
func IsEmeaBrokerManifestWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerManifestByDeductibleAmount returns every emea broker manifest matching the deductible amount.
func (s *Store) FindEmeaBrokerManifestByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaBrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, line_count, tax_amount, container_count, vessel_name
		FROM qnm.emea_broker_manifest WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerManifestByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerManifest
	for rows.Next() {
		var r EmeaBrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.ContainerCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerManifestByVesselName returns every emea broker manifest matching the vessel name.
func (s *Store) FindEmeaBrokerManifestByVesselName(ctx context.Context, vesselName string) ([]EmeaBrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, line_count, tax_amount, container_count, vessel_name
		FROM qnm.emea_broker_manifest WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerManifestByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerManifest
	for rows.Next() {
		var r EmeaBrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.ContainerCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerManifestByDeductibleAmount2 returns every emea broker manifest matching the deductible amount.
func (s *Store) FindEmeaBrokerManifestByDeductibleAmount2(ctx context.Context, deductibleAmount float64) ([]EmeaBrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, line_count, tax_amount, container_count, vessel_name
		FROM qnm.emea_broker_manifest WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerManifestByDeductibleAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerManifest
	for rows.Next() {
		var r EmeaBrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.ContainerCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

