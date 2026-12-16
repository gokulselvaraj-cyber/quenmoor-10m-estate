// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityreserve

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads liability reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityReserveByReserveNo returns every liability reserve matching the reserve no.
func (s *Store) FindLiabilityReserveByReserveNo(ctx context.Context, reserveNo string) ([]LiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, net_amount, remarks, gross_amount, peril_code
		FROM qnm.liability_reserve WHERE reserve_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReserve
	for rows.Next() {
		var r LiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.NetAmount, &r.Remarks, &r.GrossAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityReserveByApprovedFlag returns every liability reserve matching the approved flag.
func (s *Store) FindLiabilityReserveByApprovedFlag(ctx context.Context, approvedFlag bool) ([]LiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, net_amount, remarks, gross_amount, peril_code
		FROM qnm.liability_reserve WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReserveByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReserve
	for rows.Next() {
		var r LiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.NetAmount, &r.Remarks, &r.GrossAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityReserveByLiabilityRef returns every liability reserve matching the liability ref.
func (s *Store) FindLiabilityReserveByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, net_amount, remarks, gross_amount, peril_code
		FROM qnm.liability_reserve WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReserveByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReserve
	for rows.Next() {
		var r LiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.NetAmount, &r.Remarks, &r.GrossAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

