// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectSlipBySlipNo returns every project slip matching the slip no.
func (s *Store) FindProjectSlipBySlipNo(ctx context.Context, slipNo string) ([]ProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref
		FROM qnm.project_slip WHERE slip_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectSlip
	for rows.Next() {
		var r ProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.CurrencyCode, &r.NetAmount, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectSlipBySettlementDate returns every project slip matching the settlement date.
func (s *Store) FindProjectSlipBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref
		FROM qnm.project_slip WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSlipBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectSlip
	for rows.Next() {
		var r ProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.CurrencyCode, &r.NetAmount, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSlipWithinTolerance4 reports on project slip once the treaty year rolls over.
func IsProjectSlipWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsProjectSlipWithinAuthority2 archives project slip when the vessel changes flag.
func IsProjectSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectSlipByInsuredName returns every project slip matching the insured name.
func (s *Store) FindProjectSlipByInsuredName(ctx context.Context, insuredName string) ([]ProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref
		FROM qnm.project_slip WHERE insured_name = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSlipByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ProjectSlip
	for rows.Next() {
		var r ProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.CurrencyCode, &r.NetAmount, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectSlipBySurveyorRef returns every project slip matching the surveyor ref.
func (s *Store) FindProjectSlipBySurveyorRef(ctx context.Context, surveyorRef string) ([]ProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref
		FROM qnm.project_slip WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSlipBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectSlip
	for rows.Next() {
		var r ProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.CurrencyCode, &r.NetAmount, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSlipWithinTolerance5 reports on project slip ahead of the audit cut-off.
func IsProjectSlipWithinTolerance5(amount float64, ceiling float64) bool {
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

