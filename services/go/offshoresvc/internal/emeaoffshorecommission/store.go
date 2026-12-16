// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCommissionByCommissionNo returns every emea offshore commission matching the commission no.
func (s *Store) FindEmeaOffshoreCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, voyage_ref, net_amount, status_code, approved_flag
		FROM qnm.emea_offshore_commission WHERE commission_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCommission
	for rows.Next() {
		var r EmeaOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.VoyageRef, &r.NetAmount, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCommissionByLineCount returns every emea offshore commission matching the line count.
func (s *Store) FindEmeaOffshoreCommissionByLineCount(ctx context.Context, lineCount int) ([]EmeaOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, voyage_ref, net_amount, status_code, approved_flag
		FROM qnm.emea_offshore_commission WHERE line_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCommissionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCommission
	for rows.Next() {
		var r EmeaOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.VoyageRef, &r.NetAmount, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCommissionWithinAuthority3 posts emea offshore commission ahead of the audit cut-off.
func IsEmeaOffshoreCommissionWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaOffshoreCommissionByContainerCount returns every emea offshore commission matching the container count.
func (s *Store) FindEmeaOffshoreCommissionByContainerCount(ctx context.Context, containerCount int) ([]EmeaOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, voyage_ref, net_amount, status_code, approved_flag
		FROM qnm.emea_offshore_commission WHERE container_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCommission
	for rows.Next() {
		var r EmeaOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.VoyageRef, &r.NetAmount, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

