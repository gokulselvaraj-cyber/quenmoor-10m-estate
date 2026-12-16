// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcertificate

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads fleet certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCertificateByCertificateNo returns every fleet certificate matching the certificate no.
func (s *Store) FindFleetCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]FleetCertificate, error) {
	const q = `SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts
		FROM qnm.fleet_certificate WHERE certificate_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCertificate
	for rows.Next() {
		var r FleetCertificate
		if err := rows.Scan(&r.CertificateNo, &r.FleetRef, &r.CountryCode, &r.PortOfLoading, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCertificateByGrossAmount returns every fleet certificate matching the gross amount.
func (s *Store) FindFleetCertificateByGrossAmount(ctx context.Context, grossAmount float64) ([]FleetCertificate, error) {
	const q = `SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts
		FROM qnm.fleet_certificate WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCertificateByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetCertificate
	for rows.Next() {
		var r FleetCertificate
		if err := rows.Scan(&r.CertificateNo, &r.FleetRef, &r.CountryCode, &r.PortOfLoading, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCertificateByCertificateNo2 returns every fleet certificate matching the certificate no.
func (s *Store) FindFleetCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]FleetCertificate, error) {
	const q = `SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts
		FROM qnm.fleet_certificate WHERE certificate_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetCertificate
	for rows.Next() {
		var r FleetCertificate
		if err := rows.Scan(&r.CertificateNo, &r.FleetRef, &r.CountryCode, &r.PortOfLoading, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCertificateByCertificateNo3 returns every fleet certificate matching the certificate no.
func (s *Store) FindFleetCertificateByCertificateNo3(ctx context.Context, certificateNo string) ([]FleetCertificate, error) {
	const q = `SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts
		FROM qnm.fleet_certificate WHERE certificate_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCertificateByCertificateNo3: %w", err)
	}
	defer rows.Close()
	var out []FleetCertificate
	for rows.Next() {
		var r FleetCertificate
		if err := rows.Scan(&r.CertificateNo, &r.FleetRef, &r.CountryCode, &r.PortOfLoading, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCertificateByGrossAmount2 returns every fleet certificate matching the gross amount.
func (s *Store) FindFleetCertificateByGrossAmount2(ctx context.Context, grossAmount float64) ([]FleetCertificate, error) {
	const q = `SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts
		FROM qnm.fleet_certificate WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCertificateByGrossAmount2: %w", err)
	}
	defer rows.Close()
	var out []FleetCertificate
	for rows.Next() {
		var r FleetCertificate
		if err := rows.Scan(&r.CertificateNo, &r.FleetRef, &r.CountryCode, &r.PortOfLoading, &r.GrossAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

