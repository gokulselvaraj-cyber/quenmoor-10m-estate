// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitpremium

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac transit premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitPremiumByPremiumNo returns every apac transit premium matching the premium no.
func (s *Store) FindApacTransitPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]ApacTransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, container_count, peril_code, broker_ref, created_by
		FROM qnm.apac_transit_premium WHERE premium_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPremium
	for rows.Next() {
		var r ApacTransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.ContainerCount, &r.PerilCode, &r.BrokerRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitPremiumByPerilCode returns every apac transit premium matching the peril code.
func (s *Store) FindApacTransitPremiumByPerilCode(ctx context.Context, perilCode string) ([]ApacTransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, container_count, peril_code, broker_ref, created_by
		FROM qnm.apac_transit_premium WHERE peril_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPremiumByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPremium
	for rows.Next() {
		var r ApacTransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.ContainerCount, &r.PerilCode, &r.BrokerRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

