// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectPremiumByPremiumNo returns every project premium matching the premium no.
func (s *Store) FindProjectPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]ProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, net_amount, surveyor_ref, settlement_date
		FROM qnm.project_premium WHERE premium_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectPremium
	for rows.Next() {
		var r ProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPremiumWithinTolerance flags project premium so finance can reconcile.
func IsProjectPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// FindProjectPremiumByNetAmount returns every project premium matching the net amount.
func (s *Store) FindProjectPremiumByNetAmount(ctx context.Context, netAmount float64) ([]ProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, net_amount, surveyor_ref, settlement_date
		FROM qnm.project_premium WHERE net_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPremiumByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectPremium
	for rows.Next() {
		var r ProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPremiumWithinLimit2 screens project premium after the broker amends the slip.
func IsProjectPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// FindProjectPremiumByCancelledFlag returns every project premium matching the cancelled flag.
func (s *Store) FindProjectPremiumByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, net_amount, surveyor_ref, settlement_date
		FROM qnm.project_premium WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPremiumByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectPremium
	for rows.Next() {
		var r ProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPremiumWithinAppetite2 screens project premium before it reaches the ledger.
func IsProjectPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectPremiumWithinLimit3 reports on project premium before it reaches the ledger.
func IsProjectPremiumWithinLimit3(amount float64, ceiling float64) bool {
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

