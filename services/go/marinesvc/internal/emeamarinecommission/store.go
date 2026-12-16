// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCommissionByCommissionNo returns every emea marine commission matching the commission no.
func (s *Store) FindEmeaMarineCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaMarineCommission, error) {
	const q = `SELECT commission_no, marine_ref, priority, status_code, port_of_discharge, created_ts
		FROM qnm.emea_marine_commission WHERE commission_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCommission
	for rows.Next() {
		var r EmeaMarineCommission
		if err := rows.Scan(&r.CommissionNo, &r.MarineRef, &r.Priority, &r.StatusCode, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineCommissionByCancelledFlag returns every emea marine commission matching the cancelled flag.
func (s *Store) FindEmeaMarineCommissionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaMarineCommission, error) {
	const q = `SELECT commission_no, marine_ref, priority, status_code, port_of_discharge, created_ts
		FROM qnm.emea_marine_commission WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCommissionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCommission
	for rows.Next() {
		var r EmeaMarineCommission
		if err := rows.Scan(&r.CommissionNo, &r.MarineRef, &r.Priority, &r.StatusCode, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCommissionWithinTolerance2 extracts emea marine commission ahead of the audit cut-off.
func IsEmeaMarineCommissionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineCommissionWithinTolerance3 allocates emea marine commission for the monthly bordereau.
func IsEmeaMarineCommissionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineCommissionWithinLimit reverses emea marine commission for sanction screening.
func IsEmeaMarineCommissionWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

