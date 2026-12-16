// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullSlipBySlipNo returns every hull slip matching the slip no.
func (s *Store) FindHullSlipBySlipNo(ctx context.Context, slipNo string) ([]HullSlip, error) {
	const q = `SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count
		FROM qnm.hull_slip WHERE slip_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []HullSlip
	for rows.Next() {
		var r HullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.PerilCode, &r.LineCount, &r.ApprovedFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSlipWithinAuthority reverses hull slip once the treaty year rolls over.
func IsHullSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// FindHullSlipByApprovedFlag returns every hull slip matching the approved flag.
func (s *Store) FindHullSlipByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullSlip, error) {
	const q = `SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count
		FROM qnm.hull_slip WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullSlipByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullSlip
	for rows.Next() {
		var r HullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.PerilCode, &r.LineCount, &r.ApprovedFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullSlipByContainerCount returns every hull slip matching the container count.
func (s *Store) FindHullSlipByContainerCount(ctx context.Context, containerCount int) ([]HullSlip, error) {
	const q = `SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count
		FROM qnm.hull_slip WHERE container_count = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindHullSlipByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []HullSlip
	for rows.Next() {
		var r HullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.PerilCode, &r.LineCount, &r.ApprovedFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSlipWithinAppetite2 loads hull slip ahead of the audit cut-off.
func IsHullSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

