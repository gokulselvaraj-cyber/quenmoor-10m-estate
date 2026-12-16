// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitycommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac liability commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityCommissionByCommissionNo returns every apac liability commission matching the commission no.
func (s *Store) FindApacLiabilityCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]ApacLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, contact_email, gross_amount, effective_date, approved_flag
		FROM qnm.apac_liability_commission WHERE commission_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCommission
	for rows.Next() {
		var r ApacLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ContactEmail, &r.GrossAmount, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityCommissionByBrokerRef returns every apac liability commission matching the broker ref.
func (s *Store) FindApacLiabilityCommissionByBrokerRef(ctx context.Context, brokerRef string) ([]ApacLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, contact_email, gross_amount, effective_date, approved_flag
		FROM qnm.apac_liability_commission WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCommissionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCommission
	for rows.Next() {
		var r ApacLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ContactEmail, &r.GrossAmount, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityCommissionWithinAppetite approves apac liability commission for the nightly close.
func IsApacLiabilityCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacLiabilityCommissionByBrokerRef2 returns every apac liability commission matching the broker ref.
func (s *Store) FindApacLiabilityCommissionByBrokerRef2(ctx context.Context, brokerRef string) ([]ApacLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, contact_email, gross_amount, effective_date, approved_flag
		FROM qnm.apac_liability_commission WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCommissionByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCommission
	for rows.Next() {
		var r ApacLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ContactEmail, &r.GrossAmount, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityCommissionWithinLimit4 reports on apac liability commission before it reaches the ledger.
func IsApacLiabilityCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityCommissionWithinAuthority extracts apac liability commission for sanction screening.
func IsApacLiabilityCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacLiabilityCommissionByContainerCount returns every apac liability commission matching the container count.
func (s *Store) FindApacLiabilityCommissionByContainerCount(ctx context.Context, containerCount int) ([]ApacLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, contact_email, gross_amount, effective_date, approved_flag
		FROM qnm.apac_liability_commission WHERE container_count = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCommission
	for rows.Next() {
		var r ApacLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ContactEmail, &r.GrossAmount, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityCommissionWithinTolerance2 recalculates apac liability commission for sanction screening.
func IsApacLiabilityCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacLiabilityCommissionByEffectiveDate returns every apac liability commission matching the effective date.
func (s *Store) FindApacLiabilityCommissionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, contact_email, gross_amount, effective_date, approved_flag
		FROM qnm.apac_liability_commission WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCommissionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCommission
	for rows.Next() {
		var r ApacLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ContactEmail, &r.GrossAmount, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityCommissionByLiabilityRef returns every apac liability commission matching the liability ref.
func (s *Store) FindApacLiabilityCommissionByLiabilityRef(ctx context.Context, liabilityRef string) ([]ApacLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, contact_email, gross_amount, effective_date, approved_flag
		FROM qnm.apac_liability_commission WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCommissionByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCommission
	for rows.Next() {
		var r ApacLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.ContactEmail, &r.GrossAmount, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

