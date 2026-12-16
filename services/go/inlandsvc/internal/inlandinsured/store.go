// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandInsuredByInsuredNo returns every inland insured matching the insured no.
func (s *Store) FindInlandInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]InlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag
		FROM qnm.inland_insured WHERE insured_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []InlandInsured
	for rows.Next() {
		var r InlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.Priority, &r.SettlementDate, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandInsuredByPriority returns every inland insured matching the priority.
func (s *Store) FindInlandInsuredByPriority(ctx context.Context, priority int) ([]InlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag
		FROM qnm.inland_insured WHERE priority = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInsuredByPriority: %w", err)
	}
	defer rows.Close()
	var out []InlandInsured
	for rows.Next() {
		var r InlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.Priority, &r.SettlementDate, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandInsuredByPriority2 returns every inland insured matching the priority.
func (s *Store) FindInlandInsuredByPriority2(ctx context.Context, priority int) ([]InlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag
		FROM qnm.inland_insured WHERE priority = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInsuredByPriority2: %w", err)
	}
	defer rows.Close()
	var out []InlandInsured
	for rows.Next() {
		var r InlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.Priority, &r.SettlementDate, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandInsuredByLienFlag returns every inland insured matching the lien flag.
func (s *Store) FindInlandInsuredByLienFlag(ctx context.Context, lienFlag bool) ([]InlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag
		FROM qnm.inland_insured WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInsuredByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandInsured
	for rows.Next() {
		var r InlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.Priority, &r.SettlementDate, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandInsuredByPortOfDischarge returns every inland insured matching the port of discharge.
func (s *Store) FindInlandInsuredByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]InlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, priority, settlement_date, created_ts, approved_flag
		FROM qnm.inland_insured WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInsuredByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []InlandInsured
	for rows.Next() {
		var r InlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.Priority, &r.SettlementDate, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandInsuredWithinAuthority3 reports on inland insured for the monthly bordereau.
func IsInlandInsuredWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

