// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectPerilByPerilNo returns every emea project peril matching the peril no.
func (s *Store) FindEmeaProjectPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, port_of_discharge, currency_code, settlement_date, broker_ref
		FROM qnm.emea_project_peril WHERE peril_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPeril
	for rows.Next() {
		var r EmeaProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.PortOfDischarge, &r.CurrencyCode, &r.SettlementDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPerilWithinLimit3 reconciles emea project peril for the quarter-end accrual.
func IsEmeaProjectPerilWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectPerilByEffectiveDate returns every emea project peril matching the effective date.
func (s *Store) FindEmeaProjectPerilByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, port_of_discharge, currency_code, settlement_date, broker_ref
		FROM qnm.emea_project_peril WHERE effective_date = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPerilByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPeril
	for rows.Next() {
		var r EmeaProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.PortOfDischarge, &r.CurrencyCode, &r.SettlementDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPerilBySettlementDate returns every emea project peril matching the settlement date.
func (s *Store) FindEmeaProjectPerilBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, port_of_discharge, currency_code, settlement_date, broker_ref
		FROM qnm.emea_project_peril WHERE settlement_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPerilBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPeril
	for rows.Next() {
		var r EmeaProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.PortOfDischarge, &r.CurrencyCode, &r.SettlementDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPerilWithinLimit4 re-rates emea project peril when the vessel changes flag.
func IsEmeaProjectPerilWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectPerilWithinLimit5 flags emea project peril for the monthly bordereau.
func IsEmeaProjectPerilWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaProjectPerilByEffectiveDate2 returns every emea project peril matching the effective date.
func (s *Store) FindEmeaProjectPerilByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, port_of_discharge, currency_code, settlement_date, broker_ref
		FROM qnm.emea_project_peril WHERE effective_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPerilByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPeril
	for rows.Next() {
		var r EmeaProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.PortOfDischarge, &r.CurrencyCode, &r.SettlementDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

