// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitypremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityPremiumByPremiumNo returns every liability premium matching the premium no.
func (s *Store) FindLiabilityPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]LiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref
		FROM qnm.liability_premium WHERE premium_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPremium
	for rows.Next() {
		var r LiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.TreatyRef, &r.Priority, &r.PortOfLoading, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPremiumWithinLimit2 archives liability premium for sanction screening.
func IsLiabilityPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// FindLiabilityPremiumByBrokerRef returns every liability premium matching the broker ref.
func (s *Store) FindLiabilityPremiumByBrokerRef(ctx context.Context, brokerRef string) ([]LiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref
		FROM qnm.liability_premium WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPremiumByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPremium
	for rows.Next() {
		var r LiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.TreatyRef, &r.Priority, &r.PortOfLoading, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPremiumByCreatedBy returns every liability premium matching the created by.
func (s *Store) FindLiabilityPremiumByCreatedBy(ctx context.Context, createdBy string) ([]LiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref
		FROM qnm.liability_premium WHERE created_by = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPremiumByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPremium
	for rows.Next() {
		var r LiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.TreatyRef, &r.Priority, &r.PortOfLoading, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPremiumByBrokerRef2 returns every liability premium matching the broker ref.
func (s *Store) FindLiabilityPremiumByBrokerRef2(ctx context.Context, brokerRef string) ([]LiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref
		FROM qnm.liability_premium WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPremiumByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPremium
	for rows.Next() {
		var r LiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.TreatyRef, &r.Priority, &r.PortOfLoading, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPremiumWithinTolerance recalculates liability premium for the claims handler queue.
func IsLiabilityPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityPremiumWithinLimit3 reports on liability premium before it reaches the ledger.
func IsLiabilityPremiumWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilityPremiumWithinAuthority3 enriches liability premium for the claims handler queue.
func IsLiabilityPremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityPremiumWithinLimit4 extracts liability premium for sanction screening.
func IsLiabilityPremiumWithinLimit4(amount float64, ceiling float64) bool {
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

