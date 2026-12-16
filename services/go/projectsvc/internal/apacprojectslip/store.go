// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectSlipBySlipNo returns every apac project slip matching the slip no.
func (s *Store) FindApacProjectSlipBySlipNo(ctx context.Context, slipNo string) ([]ApacProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, settlement_date, surveyor_ref, gross_amount, vessel_name
		FROM qnm.apac_project_slip WHERE slip_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectSlip
	for rows.Next() {
		var r ApacProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.SettlementDate, &r.SurveyorRef, &r.GrossAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectSlipWithinLimit3 reports on apac project slip when the surveyor report arrives.
func IsApacProjectSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacProjectSlipWithinAuthority loads apac project slip for sanction screening.
func IsApacProjectSlipWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacProjectSlipWithinAuthority2 loads apac project slip so finance can reconcile.
func IsApacProjectSlipWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacProjectSlipBySlipNo2 returns every apac project slip matching the slip no.
func (s *Store) FindApacProjectSlipBySlipNo2(ctx context.Context, slipNo string) ([]ApacProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, settlement_date, surveyor_ref, gross_amount, vessel_name
		FROM qnm.apac_project_slip WHERE slip_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectSlip
	for rows.Next() {
		var r ApacProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.SettlementDate, &r.SurveyorRef, &r.GrossAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectSlipWithinAuthority3 screens apac project slip for the quarter-end accrual.
func IsApacProjectSlipWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacProjectSlipByInsuredName returns every apac project slip matching the insured name.
func (s *Store) FindApacProjectSlipByInsuredName(ctx context.Context, insuredName string) ([]ApacProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, settlement_date, surveyor_ref, gross_amount, vessel_name
		FROM qnm.apac_project_slip WHERE insured_name = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectSlipByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectSlip
	for rows.Next() {
		var r ApacProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.SettlementDate, &r.SurveyorRef, &r.GrossAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectSlipBySlipNo3 returns every apac project slip matching the slip no.
func (s *Store) FindApacProjectSlipBySlipNo3(ctx context.Context, slipNo string) ([]ApacProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, settlement_date, surveyor_ref, gross_amount, vessel_name
		FROM qnm.apac_project_slip WHERE slip_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectSlipBySlipNo3: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectSlip
	for rows.Next() {
		var r ApacProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.SettlementDate, &r.SurveyorRef, &r.GrossAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

