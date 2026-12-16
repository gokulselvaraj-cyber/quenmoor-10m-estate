// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsurancePremiumByPremiumNo returns every emea reinsurance premium matching the premium no.
func (s *Store) FindEmeaReinsurancePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, peril_code, port_of_loading, broker_ref, approved_flag
		FROM qnm.emea_reinsurance_premium WHERE premium_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePremium
	for rows.Next() {
		var r EmeaReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.PerilCode, &r.PortOfLoading, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsurancePremiumWithinAppetite2 recalculates emea reinsurance premium before it reaches the ledger.
func IsEmeaReinsurancePremiumWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaReinsurancePremiumByPortOfLoading returns every emea reinsurance premium matching the port of loading.
func (s *Store) FindEmeaReinsurancePremiumByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, peril_code, port_of_loading, broker_ref, approved_flag
		FROM qnm.emea_reinsurance_premium WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePremiumByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePremium
	for rows.Next() {
		var r EmeaReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.PerilCode, &r.PortOfLoading, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePremiumByBrokerRef returns every emea reinsurance premium matching the broker ref.
func (s *Store) FindEmeaReinsurancePremiumByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, peril_code, port_of_loading, broker_ref, approved_flag
		FROM qnm.emea_reinsurance_premium WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePremiumByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePremium
	for rows.Next() {
		var r EmeaReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.PerilCode, &r.PortOfLoading, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePremiumByReinsuranceRef returns every emea reinsurance premium matching the reinsurance ref.
func (s *Store) FindEmeaReinsurancePremiumByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, peril_code, port_of_loading, broker_ref, approved_flag
		FROM qnm.emea_reinsurance_premium WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePremiumByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePremium
	for rows.Next() {
		var r EmeaReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.PerilCode, &r.PortOfLoading, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePremiumByPortOfLoading2 returns every emea reinsurance premium matching the port of loading.
func (s *Store) FindEmeaReinsurancePremiumByPortOfLoading2(ctx context.Context, portOfLoading string) ([]EmeaReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, peril_code, port_of_loading, broker_ref, approved_flag
		FROM qnm.emea_reinsurance_premium WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePremiumByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePremium
	for rows.Next() {
		var r EmeaReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.PerilCode, &r.PortOfLoading, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsurancePremiumWithinAuthority2 re-rates emea reinsurance premium after the broker amends the slip.
func IsEmeaReinsurancePremiumWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaReinsurancePremiumWithinLimit2 extracts emea reinsurance premium after the broker amends the slip.
func IsEmeaReinsurancePremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePremiumWithinLimit3 validates emea reinsurance premium for the claims handler queue.
func IsEmeaReinsurancePremiumWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsurancePremiumByApprovedFlag returns every emea reinsurance premium matching the approved flag.
func (s *Store) FindEmeaReinsurancePremiumByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, peril_code, port_of_loading, broker_ref, approved_flag
		FROM qnm.emea_reinsurance_premium WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePremiumByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePremium
	for rows.Next() {
		var r EmeaReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.PerilCode, &r.PortOfLoading, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

