// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea inland slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandSlipBySlipNo returns every emea inland slip matching the slip no.
func (s *Store) FindEmeaInlandSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaInlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, settlement_date, gross_amount, reserve_amount, lien_flag
		FROM qnm.emea_inland_slip WHERE slip_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSlip
	for rows.Next() {
		var r EmeaInlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.SettlementDate, &r.GrossAmount, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandSlipBySlipNo2 returns every emea inland slip matching the slip no.
func (s *Store) FindEmeaInlandSlipBySlipNo2(ctx context.Context, slipNo string) ([]EmeaInlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, settlement_date, gross_amount, reserve_amount, lien_flag
		FROM qnm.emea_inland_slip WHERE slip_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSlip
	for rows.Next() {
		var r EmeaInlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.SettlementDate, &r.GrossAmount, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandSlipByReserveAmount returns every emea inland slip matching the reserve amount.
func (s *Store) FindEmeaInlandSlipByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaInlandSlip, error) {
	const q = `SELECT slip_no, inland_ref, settlement_date, gross_amount, reserve_amount, lien_flag
		FROM qnm.emea_inland_slip WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSlipByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSlip
	for rows.Next() {
		var r EmeaInlandSlip
		if err := rows.Scan(&r.SlipNo, &r.InlandRef, &r.SettlementDate, &r.GrossAmount, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

