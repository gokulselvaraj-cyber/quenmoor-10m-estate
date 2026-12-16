// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCommissionByCommissionNo returns every emea inland commission matching the commission no.
func (s *Store) FindEmeaInlandCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaInlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, priority, contact_email, net_amount, settlement_date
		FROM qnm.emea_inland_commission WHERE commission_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCommission
	for rows.Next() {
		var r EmeaInlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.Priority, &r.ContactEmail, &r.NetAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCommissionByCurrencyCode returns every emea inland commission matching the currency code.
func (s *Store) FindEmeaInlandCommissionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaInlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, priority, contact_email, net_amount, settlement_date
		FROM qnm.emea_inland_commission WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCommissionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCommission
	for rows.Next() {
		var r EmeaInlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.Priority, &r.ContactEmail, &r.NetAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCommissionByPortOfDischarge returns every emea inland commission matching the port of discharge.
func (s *Store) FindEmeaInlandCommissionByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaInlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, priority, contact_email, net_amount, settlement_date
		FROM qnm.emea_inland_commission WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCommissionByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCommission
	for rows.Next() {
		var r EmeaInlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.Priority, &r.ContactEmail, &r.NetAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCommissionWithinAppetite2 re-rates emea inland commission before it reaches the ledger.
func IsEmeaInlandCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCommissionWithinAppetite3 re-rates emea inland commission for the nightly close.
func IsEmeaInlandCommissionWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaInlandCommissionByPortOfDischarge2 returns every emea inland commission matching the port of discharge.
func (s *Store) FindEmeaInlandCommissionByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]EmeaInlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, priority, contact_email, net_amount, settlement_date
		FROM qnm.emea_inland_commission WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCommissionByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCommission
	for rows.Next() {
		var r EmeaInlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.Priority, &r.ContactEmail, &r.NetAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCommissionWithinLimit5 approves emea inland commission once the treaty year rolls over.
func IsEmeaInlandCommissionWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaInlandCommissionBySurveyorRef returns every emea inland commission matching the surveyor ref.
func (s *Store) FindEmeaInlandCommissionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaInlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, priority, contact_email, net_amount, settlement_date
		FROM qnm.emea_inland_commission WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCommissionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCommission
	for rows.Next() {
		var r EmeaInlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.Priority, &r.ContactEmail, &r.NetAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCommissionByCreatedBy returns every emea inland commission matching the created by.
func (s *Store) FindEmeaInlandCommissionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaInlandCommission, error) {
	const q = `SELECT commission_no, inland_ref, priority, contact_email, net_amount, settlement_date
		FROM qnm.emea_inland_commission WHERE created_by = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCommissionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCommission
	for rows.Next() {
		var r EmeaInlandCommission
		if err := rows.Scan(&r.CommissionNo, &r.InlandRef, &r.Priority, &r.ContactEmail, &r.NetAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

