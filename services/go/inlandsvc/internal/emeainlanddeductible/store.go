// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlanddeductible

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea inland deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandDeductibleByDeductibleNo returns every emea inland deductible matching the deductible no.
func (s *Store) FindEmeaInlandDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaInlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, deductible_amount, net_amount, treaty_ref, port_of_loading
		FROM qnm.emea_inland_deductible WHERE deductible_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDeductible
	for rows.Next() {
		var r EmeaInlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.DeductibleAmount, &r.NetAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDeductibleByEffectiveDate returns every emea inland deductible matching the effective date.
func (s *Store) FindEmeaInlandDeductibleByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaInlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, deductible_amount, net_amount, treaty_ref, port_of_loading
		FROM qnm.emea_inland_deductible WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDeductibleByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDeductible
	for rows.Next() {
		var r EmeaInlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.DeductibleAmount, &r.NetAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDeductibleByDeductibleNo2 returns every emea inland deductible matching the deductible no.
func (s *Store) FindEmeaInlandDeductibleByDeductibleNo2(ctx context.Context, deductibleNo string) ([]EmeaInlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, deductible_amount, net_amount, treaty_ref, port_of_loading
		FROM qnm.emea_inland_deductible WHERE deductible_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDeductibleByDeductibleNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDeductible
	for rows.Next() {
		var r EmeaInlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.DeductibleAmount, &r.NetAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDeductibleByGrossAmount returns every emea inland deductible matching the gross amount.
func (s *Store) FindEmeaInlandDeductibleByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaInlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, deductible_amount, net_amount, treaty_ref, port_of_loading
		FROM qnm.emea_inland_deductible WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDeductibleByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDeductible
	for rows.Next() {
		var r EmeaInlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.DeductibleAmount, &r.NetAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDeductibleByNetAmount returns every emea inland deductible matching the net amount.
func (s *Store) FindEmeaInlandDeductibleByNetAmount(ctx context.Context, netAmount float64) ([]EmeaInlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, deductible_amount, net_amount, treaty_ref, port_of_loading
		FROM qnm.emea_inland_deductible WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDeductibleByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDeductible
	for rows.Next() {
		var r EmeaInlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.DeductibleAmount, &r.NetAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDeductibleByDeductibleAmount returns every emea inland deductible matching the deductible amount.
func (s *Store) FindEmeaInlandDeductibleByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaInlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, deductible_amount, net_amount, treaty_ref, port_of_loading
		FROM qnm.emea_inland_deductible WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDeductibleByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDeductible
	for rows.Next() {
		var r EmeaInlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.DeductibleAmount, &r.NetAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

