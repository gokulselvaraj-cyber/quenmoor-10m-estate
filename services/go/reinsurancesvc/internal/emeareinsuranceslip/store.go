// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceSlipBySlipNo returns every emea reinsurance slip matching the slip no.
func (s *Store) FindEmeaReinsuranceSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, country_code, line_count, reserve_amount, port_of_discharge
		FROM qnm.emea_reinsurance_slip WHERE slip_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSlip
	for rows.Next() {
		var r EmeaReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.CountryCode, &r.LineCount, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceSlipWithinTolerance3 validates emea reinsurance slip for the nightly close.
func IsEmeaReinsuranceSlipWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceSlipByPortOfDischarge returns every emea reinsurance slip matching the port of discharge.
func (s *Store) FindEmeaReinsuranceSlipByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaReinsuranceSlip, error) {
	const q = `SELECT slip_no, reinsurance_ref, country_code, line_count, reserve_amount, port_of_discharge
		FROM qnm.emea_reinsurance_slip WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSlipByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSlip
	for rows.Next() {
		var r EmeaReinsuranceSlip
		if err := rows.Scan(&r.SlipNo, &r.ReinsuranceRef, &r.CountryCode, &r.LineCount, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

