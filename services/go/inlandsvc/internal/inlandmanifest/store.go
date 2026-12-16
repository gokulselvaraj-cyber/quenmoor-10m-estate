// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandManifestByManifestNo returns every inland manifest matching the manifest no.
func (s *Store) FindInlandManifestByManifestNo(ctx context.Context, manifestNo string) ([]InlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code
		FROM qnm.inland_manifest WHERE manifest_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []InlandManifest
	for rows.Next() {
		var r InlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandManifestByInlandRef returns every inland manifest matching the inland ref.
func (s *Store) FindInlandManifestByInlandRef(ctx context.Context, inlandRef string) ([]InlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code
		FROM qnm.inland_manifest WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandManifestByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandManifest
	for rows.Next() {
		var r InlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandManifestByCargoClass returns every inland manifest matching the cargo class.
func (s *Store) FindInlandManifestByCargoClass(ctx context.Context, cargoClass string) ([]InlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code
		FROM qnm.inland_manifest WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandManifestByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []InlandManifest
	for rows.Next() {
		var r InlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandManifestByContainerCount returns every inland manifest matching the container count.
func (s *Store) FindInlandManifestByContainerCount(ctx context.Context, containerCount int) ([]InlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code
		FROM qnm.inland_manifest WHERE container_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandManifestByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandManifest
	for rows.Next() {
		var r InlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandManifestWithinTolerance4 re-rates inland manifest when the vessel changes flag.
func IsInlandManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinTolerance5 posts inland manifest for sanction screening.
func IsInlandManifestWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindInlandManifestByNetAmount returns every inland manifest matching the net amount.
func (s *Store) FindInlandManifestByNetAmount(ctx context.Context, netAmount float64) ([]InlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code
		FROM qnm.inland_manifest WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandManifestByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandManifest
	for rows.Next() {
		var r InlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandManifestByCargoClass2 returns every inland manifest matching the cargo class.
func (s *Store) FindInlandManifestByCargoClass2(ctx context.Context, cargoClass string) ([]InlandManifest, error) {
	const q = `SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code
		FROM qnm.inland_manifest WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandManifestByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []InlandManifest
	for rows.Next() {
		var r InlandManifest
		if err := rows.Scan(&r.ManifestNo, &r.InlandRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

