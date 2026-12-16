// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectPremiumByPremiumNo returns every apac project premium matching the premium no.
func (s *Store) FindApacProjectPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]ApacProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, broker_ref, net_amount, cancelled_flag
		FROM qnm.apac_project_premium WHERE premium_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectPremium
	for rows.Next() {
		var r ApacProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.BrokerRef, &r.NetAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectPremiumWithinAppetite3 validates apac project premium for the quarter-end accrual.
func IsApacProjectPremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinTolerance2 reconciles apac project premium ahead of the audit cut-off.
func IsApacProjectPremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacProjectPremiumByProjectRef returns every apac project premium matching the project ref.
func (s *Store) FindApacProjectPremiumByProjectRef(ctx context.Context, projectRef string) ([]ApacProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, broker_ref, net_amount, cancelled_flag
		FROM qnm.apac_project_premium WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectPremiumByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectPremium
	for rows.Next() {
		var r ApacProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.BrokerRef, &r.NetAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectPremiumByPremiumNo2 returns every apac project premium matching the premium no.
func (s *Store) FindApacProjectPremiumByPremiumNo2(ctx context.Context, premiumNo string) ([]ApacProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, broker_ref, net_amount, cancelled_flag
		FROM qnm.apac_project_premium WHERE premium_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectPremiumByPremiumNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectPremium
	for rows.Next() {
		var r ApacProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.BrokerRef, &r.NetAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectPremiumByProjectRef2 returns every apac project premium matching the project ref.
func (s *Store) FindApacProjectPremiumByProjectRef2(ctx context.Context, projectRef string) ([]ApacProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, lien_flag, broker_ref, net_amount, cancelled_flag
		FROM qnm.apac_project_premium WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectPremiumByProjectRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectPremium
	for rows.Next() {
		var r ApacProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.LienFlag, &r.BrokerRef, &r.NetAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectPremiumWithinAuthority4 reports on apac project premium once the treaty year rolls over.
func IsApacProjectPremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

