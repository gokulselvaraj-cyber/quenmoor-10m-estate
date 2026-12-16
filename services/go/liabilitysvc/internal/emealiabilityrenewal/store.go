// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityrenewal

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea liability renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityRenewalByRenewalNo returns every emea liability renewal matching the renewal no.
func (s *Store) FindEmeaLiabilityRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaLiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, voyage_ref, cargo_class, remarks, status_code
		FROM qnm.emea_liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRenewal
	for rows.Next() {
		var r EmeaLiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.VoyageRef, &r.CargoClass, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRenewalByStatusCode returns every emea liability renewal matching the status code.
func (s *Store) FindEmeaLiabilityRenewalByStatusCode(ctx context.Context, statusCode string) ([]EmeaLiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, voyage_ref, cargo_class, remarks, status_code
		FROM qnm.emea_liability_renewal WHERE status_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRenewalByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRenewal
	for rows.Next() {
		var r EmeaLiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.VoyageRef, &r.CargoClass, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRenewalByPortOfLoading returns every emea liability renewal matching the port of loading.
func (s *Store) FindEmeaLiabilityRenewalByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaLiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, voyage_ref, cargo_class, remarks, status_code
		FROM qnm.emea_liability_renewal WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRenewalByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRenewal
	for rows.Next() {
		var r EmeaLiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.VoyageRef, &r.CargoClass, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRenewalByRemarks returns every emea liability renewal matching the remarks.
func (s *Store) FindEmeaLiabilityRenewalByRemarks(ctx context.Context, remarks string) ([]EmeaLiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, voyage_ref, cargo_class, remarks, status_code
		FROM qnm.emea_liability_renewal WHERE remarks = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRenewalByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRenewal
	for rows.Next() {
		var r EmeaLiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.VoyageRef, &r.CargoClass, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

