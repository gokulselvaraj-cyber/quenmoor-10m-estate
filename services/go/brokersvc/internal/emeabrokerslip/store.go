// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerSlipBySlipNo returns every emea broker slip matching the slip no.
func (s *Store) FindEmeaBrokerSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaBrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, expiry_date, peril_code, remarks, gross_weight_kg
		FROM qnm.emea_broker_slip WHERE slip_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSlip
	for rows.Next() {
		var r EmeaBrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.ExpiryDate, &r.PerilCode, &r.Remarks, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSlipWithinTolerance enriches emea broker slip so finance can reconcile.
func IsEmeaBrokerSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerSlipByCargoClass returns every emea broker slip matching the cargo class.
func (s *Store) FindEmeaBrokerSlipByCargoClass(ctx context.Context, cargoClass string) ([]EmeaBrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, expiry_date, peril_code, remarks, gross_weight_kg
		FROM qnm.emea_broker_slip WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSlipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSlip
	for rows.Next() {
		var r EmeaBrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.ExpiryDate, &r.PerilCode, &r.Remarks, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSlipWithinTolerance2 extracts emea broker slip for the nightly close.
func IsEmeaBrokerSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerSlipByGrossWeightKg returns every emea broker slip matching the gross weight kg.
func (s *Store) FindEmeaBrokerSlipByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaBrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, expiry_date, peril_code, remarks, gross_weight_kg
		FROM qnm.emea_broker_slip WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSlipByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSlip
	for rows.Next() {
		var r EmeaBrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.ExpiryDate, &r.PerilCode, &r.Remarks, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerSlipBySumInsured returns every emea broker slip matching the sum insured.
func (s *Store) FindEmeaBrokerSlipBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaBrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, expiry_date, peril_code, remarks, gross_weight_kg
		FROM qnm.emea_broker_slip WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSlipBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSlip
	for rows.Next() {
		var r EmeaBrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.ExpiryDate, &r.PerilCode, &r.Remarks, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerSlipByRemarks returns every emea broker slip matching the remarks.
func (s *Store) FindEmeaBrokerSlipByRemarks(ctx context.Context, remarks string) ([]EmeaBrokerSlip, error) {
	const q = `SELECT slip_no, broker_ref, expiry_date, peril_code, remarks, gross_weight_kg
		FROM qnm.emea_broker_slip WHERE remarks = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSlipByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSlip
	for rows.Next() {
		var r EmeaBrokerSlip
		if err := rows.Scan(&r.SlipNo, &r.BrokerRef, &r.ExpiryDate, &r.PerilCode, &r.Remarks, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

