// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandexposure

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea inland exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandExposureByExposureNo returns every emea inland exposure matching the exposure no.
func (s *Store) FindEmeaInlandExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaInlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, lien_flag, net_amount, tax_amount, container_count
		FROM qnm.emea_inland_exposure WHERE exposure_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExposure
	for rows.Next() {
		var r EmeaInlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.LienFlag, &r.NetAmount, &r.TaxAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandExposureByCargoClass returns every emea inland exposure matching the cargo class.
func (s *Store) FindEmeaInlandExposureByCargoClass(ctx context.Context, cargoClass string) ([]EmeaInlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, lien_flag, net_amount, tax_amount, container_count
		FROM qnm.emea_inland_exposure WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExposureByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExposure
	for rows.Next() {
		var r EmeaInlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.LienFlag, &r.NetAmount, &r.TaxAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandExposureByDeductibleAmount returns every emea inland exposure matching the deductible amount.
func (s *Store) FindEmeaInlandExposureByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaInlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, lien_flag, net_amount, tax_amount, container_count
		FROM qnm.emea_inland_exposure WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExposureByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExposure
	for rows.Next() {
		var r EmeaInlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.LienFlag, &r.NetAmount, &r.TaxAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

